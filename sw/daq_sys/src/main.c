#include <stdio.h>


#include "xparameters.h"
#include "netif/xadapter.h"
#include "platform_config.h"
#include "xil_printf.h"
#include "rfdc.h"
#include "xilfpga.h"
#include "xilfpga_pcap.h"
#include "xspips.h"             /* SPI device driver */
#include "xil_io.h"
#include "lwip/dhcp.h"
#include "xilskey_eps_zynqmp.h"
#include "pl_fw_version.h"
#include "lmk04828/lmk04828.h"
#include "stdio.h"
#include "cmac.h"
#include "gpio.h"
#include "config.h"

int main_thread();
//void print_echo_app_header();
void udp_server_thread(void *);

void lwip_init();

extern volatile int dhcp_timoutcntr;
err_t dhcp_start(struct netif *netif);

#define THREAD_STACKSIZE 1024

static struct netif server_netif;
struct netif *echo_netif;

static struct netif sfp_netif;


void
print_ip(char *msg, ip_addr_t *ip)
{
	xil_printf(msg);
	xil_printf("%d.%d.%d.%d\n\r", ip4_addr1(ip), ip4_addr2(ip),
			ip4_addr3(ip), ip4_addr4(ip));
}

void
print_ip_settings(ip_addr_t *ip, ip_addr_t *mask, ip_addr_t *gw)
{

	print_ip("Board IP: ", ip);
	print_ip("Netmask : ", mask);
	print_ip("Gateway : ", gw);
}

int main()
{
	init_lmk04828(DEFAULT_CLK_SRC);
	msleep(100);
	set_pps_sel(DEFAULT_PPS_SRC);
	print_fw_version();
	printf("lmk04828 initialized\n");
	sys_thread_new("main_thrd", (void(*)(void*))main_thread, 0,
	                THREAD_STACKSIZE,
	                DEFAULT_THREAD_PRIO);
	init_cmac();
	msleep(100);
	init_rfdc();
	vTaskStartScheduler();
	while(1);
	return 0;
}

void dna2mac(const uint32_t* dna, unsigned char* mac)
{
    /*
     * dna 是 uint32_t[3]，假定 dna[0] 是最低 32 bit，
     * dna[2] 是最高 32 bit（Vivado 读出来基本都是这样）。
     */

    uint64_t low48 = 0;

    // 取 DNA 的最低 48bit（dna[0] 的 32bit + dna[1] 的低 16bit）
    low48 = ((uint64_t)dna[1] & 0xFFFFULL) << 32;
    low48 |= dna[0];

    // MAC[0]：设置为本地管理地址 LA bit=1 且单播地址 multicast bit=0
    mac[0] = 0x02;

    // 填充剩余 5 个字节
    mac[1] = (low48 >> 40) & 0xFF;
    mac[2] = (low48 >> 32) & 0xFF;
    mac[3] = (low48 >> 24) & 0xFF;
    mac[4] = (low48 >> 16) & 0xFF;
    mac[5] = (low48 >> 8)  & 0xFF;
}

void network_thread(void *p)
{
    struct netif *netif;
	u32 dna[4]={0,0,0,0};
	XilSKey_ZynqMp_EfusePs_ReadDna(dna);
    /* the mac address of the board. this should be unique per board */
    unsigned char mac_ethernet_address[] = { 0x00, 0x0a, 0x35, 0x00, 0x01, 0x02 };
	dna2mac(dna, mac_ethernet_address);
    ip_addr_t ipaddr, netmask, gw;
    int mscnt = 0;

    netif = &server_netif;

    xil_printf("\r\n\r\n");
    xil_printf("-----lwIP Socket Mode Echo server Demo Application ------\r\n");



	ipaddr.addr = 0;
	gw.addr = 0;
	netmask.addr = 0;

	//XPAR_GEM0_BASEADDR


    /* Add network interface to the netif_list, and set it as default */
    if (!xemac_add(netif, &ipaddr, &netmask, &gw, mac_ethernet_address, PLATFORM_EMAC_BASEADDR)) {
	//if (!xemac_add(netif, &ipaddr, &netmask, &gw, mac_ethernet_address, XPAR_GEM0_BASEADDR)) {
	xil_printf("Error adding N/W interface\r\n");
	return;
    }

    netif_set_default(netif);

    /* specify that the network if is up */
    netif_set_up(netif);

    /* start packet receive thread - required for lwIP operation */
    sys_thread_new("xemacif_input_thread", (void(*)(void*))xemacif_input_thread, netif,
            THREAD_STACKSIZE,
            DEFAULT_THREAD_PRIO);

    dhcp_start(netif);
    while (1) {
		vTaskDelay(DHCP_FINE_TIMER_MSECS / portTICK_RATE_MS);
		dhcp_fine_tmr();
		mscnt += DHCP_FINE_TIMER_MSECS;
		if (mscnt >= DHCP_COARSE_TIMER_SECS*1000) {
			dhcp_coarse_tmr();
			mscnt = 0;
		}
	}
    return;
}

int main_thread()
{
	int mscnt = 0;
	


	/* initialize lwIP before calling sys_thread_new */
    lwip_init();

    /* any thread using lwIP should be created using sys_thread_new */
    sys_thread_new("NW_THRD", network_thread, NULL,
		THREAD_STACKSIZE,
            DEFAULT_THREAD_PRIO);

    while (1) {
	vTaskDelay(DHCP_FINE_TIMER_MSECS / portTICK_RATE_MS);
		if (server_netif.ip_addr.addr) {
			xil_printf("DHCP request success\r\n");
			print_ip_settings(&(server_netif.ip_addr), &(server_netif.netmask), &(server_netif.gw));
			//print_echo_app_header();
			xil_printf("\r\n");
			sys_thread_new("echod", udp_server_thread, 0,
					THREAD_STACKSIZE,
					DEFAULT_THREAD_PRIO);
			break;
		}
		mscnt += DHCP_FINE_TIMER_MSECS;
		if (mscnt >= DHCP_COARSE_TIMER_SECS * 2000) {
			xil_printf("ERROR: DHCP request timed out\r\n");
			xil_printf("Configuring default IP of 192.168.1.10\r\n");
			IP4_ADDR(&(server_netif.ip_addr),  192, 168, 1, 10);
			IP4_ADDR(&(server_netif.netmask), 255, 255, 255,  0);
			IP4_ADDR(&(server_netif.gw),  192, 168, 1, 1);
			print_ip_settings(&(server_netif.ip_addr), &(server_netif.netmask), &(server_netif.gw));
			/* print all application headers */
			xil_printf("\r\n");
			xil_printf("%20s %6s %s\r\n", "Server", "Port", "Connect With..");
			xil_printf("%20s %6s %s\r\n", "--------------------", "------", "--------------------");
			
			//print_echo_app_header();
			xil_printf("\r\n");
			sys_thread_new("echod", udp_server_thread, 0,
					THREAD_STACKSIZE,
					DEFAULT_THREAD_PRIO);
			break;
		}
	}
    vTaskDelete(NULL);
    return 0;
}
