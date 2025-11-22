#include "xil_printf.h"
#include <xil_io.h>

#include "udp_server.h"
#include "gpio.h"

#define __BAREMETAL__
#include "rfdc.h"
#include <xrfdc.h>
#include "pl_fw_version.h"
#include "rfdc.h"
#include "lmk04828/lmk04828.h"
#include <stdio.h>
#include <string.h>
#include <xil_io.h>
#include <xparameters.h>

#include "lwip/def.h"
#include "lwip/sockets.h"
#include "netif/xadapter.h"
#include "lwipopts.h"
#include "xil_printf.h"
#include "FreeRTOS.h"
#include "task.h"
#include "config.h"

#define THREAD_STACKSIZE 1024
/*
 * Max number of telnet connections that this application can serve.
 * The existing implementation does not support closing of an existing telnet.
 * Once a telnet connection is made, it stays for ever.
 */
#define MAX_CONNECTIONS 8
int new_sd[MAX_CONNECTIONS];
int connection_index;
void stop_stream();

u16_t echo_port = 3000;

// void print_echo_app_header()
// {
//     xil_printf("%20s %6d %s\r\n", "echo server",
//                         echo_port,
//                         "$ telnet <board_ip> 7");

// }

u32_t rfdc_restart_cnt(){
	return Xil_In32(XPAR_RFDC0_BASEADDR+0x0038)&0x000000ff;
}

u32_t get_clk_cnt0(){
	return Xil_In32(XPAR_MKCLKCNT_1_BASEADDR);
}

u32_t get_clk_cnt1(){
	return Xil_In32(XPAR_MKCLKCNT_1_BASEADDR+0x0008);
}

u32 transmitting_pin(){
	return Xil_In32(XPAR_AXI_GPIO_1_BASEADDR)&0x01;
}

u32 stream_state(){
	return Xil_In32(XPAR_AXI_GPIO_0_BASEADDR)+(Xil_In32(XPAR_AXI_GPIO_1_BASEADDR)<<8);
}




void print_addr(struct sockaddr_in* addr){
	uint32_t ip=ntohl(addr->sin_addr.s_addr);
	uint16_t port=ntohs (addr->sin_port);
	uint32_t ip1=(ip>>24)&0xff;
	uint32_t ip2=(ip>>16)&0xff;
	uint32_t ip3=(ip>>8)&0xff;
	uint32_t ip4=(ip>>0)&0xff;
	printf("ip=%03d.%03d.%03d.%03d port: %04d\n", ip1, ip2, ip3, ip4, port);
}

void query_handler(const struct sockaddr_in* saddr, char* recv_buf, int sock){
	struct Query* pq=recv_buf;
	u32_t msg_id=pq->msg_id;
	u32_t cnt1=get_clk_cnt1();
	u32_t cnt0=get_clk_cnt0();
	struct QueryReply qr={
		.msg_type=0xff000001,
		.msg_id=msg_id,
		.fw_ver=get_fw_version(),
        .tick_cnt1=cnt1,
        .tick_cnt2=cnt0+cnt1,
        .trans_state=stream_state(),
        .locked=is_locked(),
		.magic=0x000001fe,
		.rfdc_restart_cnt=rfdc_restart_cnt()
		};
	lwip_sendto(sock, (void*) &qr, sizeof(qr), 0, (const struct sockaddr*)saddr, sizeof(*saddr));
}

void setclk_handler(const struct sockaddr_in* saddr, char* recv_buf, int sock){
	struct SetClk* pmsg=recv_buf;
	u32_t msg_id=pmsg->msg_id;
	u32_t clk_src=pmsg->clk_src;
	u32_t pps_src=pmsg->pps_src;
	stop_stream();
	//set_pps_sel(EXT_PPS);
	ClockSource cs=clk_src;
	LockState ls=init_lmk04828(cs);

	printf("pps src=%d\n", pps_src);
	set_pps_sel(pps_src);
	struct SetClkReply reply={.msg_type=0xff00000c, .msg_id=msg_id, .clk_state=ls};
	stop_stream();
	lwip_sendto(sock, (void*)&reply, sizeof(reply), 0,  (const struct sockaddr*)saddr, sizeof(*saddr));
}

void bitshift_handler(const struct sockaddr_in* saddr, char* recv_buf, int sock){
	struct BitShift* pmsg=recv_buf;
	u32_t msg_id=pmsg->msg_id;
	struct BitShiftReply reply={.msg_type=0xff000006, .msg_id=msg_id};
	set_bit_shift(pmsg->shift_bits);
	lwip_sendto(sock, (void*)&reply, sizeof(reply), 0,  (const struct sockaddr*)saddr, sizeof(*saddr));
}

void invalid_msg_handler(const struct sockaddr_in* saddr, char* recv_buf, int sock){
	u32_t msg_id=*(u32_t*)(recv_buf+4);
	struct InvalidMsg msg={
		.msg_type=0xffffffff,
		.msg_id=msg_id,
		.err_code=0xaa55aa55,
		.len=4,
		.desc="err",
	};
	lwip_sendto(sock, (void*) &msg, sizeof(msg), 0, (const struct sockaddr*)saddr, sizeof(*saddr));
}


void start_stream(){
	u32_t wire_value=Xil_In32(XPAR_AXI_GPIO_0_BASEADDR);
	wire_value|=0x01;
	Xil_Out32(XPAR_AXI_GPIO_0_BASEADDR, wire_value);
	msleep(10);
	wire_value|=0x03;
	Xil_Out32(XPAR_AXI_GPIO_0_BASEADDR, wire_value);
}

void stop_stream(){
	u32_t wire_value=Xil_In32(XPAR_AXI_GPIO_0_BASEADDR);
	wire_value&=0x01;
	Xil_Out32(XPAR_AXI_GPIO_0_BASEADDR, wire_value);
	msleep(10);
	wire_value&=0x00;
	Xil_Out32(XPAR_AXI_GPIO_0_BASEADDR, wire_value);
	while(transmitting_pin()){
		msleep(10);
	}
}

void sync_handler(const struct sockaddr_in* saddr, char* recv_buf, int sock){
	u32_t msg_id=*(u32_t*)(recv_buf+4);
	stop_stream();
	//init_lmk04828(CLK_SRC);
	msleep(10);
	//PPS_SRC;
	//set_pps_sel(PPS_SRC);
	u32_t sync_result=init_rfdc();
	if(sync_result==XRFDC_MTS_OK)
		{
		struct SyncReply msg={
			.msg_type=0xff000002,
			.msg_id=msg_id
		};
		
		lwip_sendto(sock, (void*) &msg, sizeof(msg), 0, (const struct sockaddr*)saddr, sizeof(*saddr));
	}else{
		struct InvalidMsg msg={
		.msg_type=0xffffffff,
		.msg_id=msg_id,
		.err_code=0x1,
		.len=9,
		.desc="sync err",
		};
		lwip_sendto(sock, (void*) &msg, sizeof(msg), 0, (const struct sockaddr*)saddr, sizeof(*saddr));
	}

	stop_stream();
}

void stream_start_handler(const struct sockaddr_in* saddr, char* recv_buf, int sock){
	u32_t msg_id=*(u32_t*)(recv_buf+4);


	start_stream();

	struct StreamStartReply msg={
		.msg_type=0xff000105,
		.msg_id=msg_id
	};
	lwip_sendto(sock, (void*) &msg, sizeof(msg), 0, (const struct sockaddr*)saddr, sizeof(*saddr));
}

void stream_stop_handler(const struct sockaddr_in* saddr, char* recv_buf, int sock){
	u32_t msg_id=*(u32_t*)(recv_buf+4);
	stop_stream();

	struct StreamStartReply reply={
		.msg_type=0xff000205,
		.msg_id=msg_id
	};
	lwip_sendto(sock, (void*) &reply, sizeof(reply), 0, (const struct sockaddr*)saddr, sizeof(*saddr));
}

void set_net_hdr(const struct sockaddr_in* saddr, char* recv_buf, int sock){
	u32_t msg_id=*(u32_t*)(recv_buf+4);
	struct SetNetHdr* net_hdr_ptr=(struct SetNetHdr*) recv_buf;
	int sel = net_hdr_ptr->port_id;
	printf("sel=%d\n", sel);
	u32_t base_addr=XPAR_MKRFDCPACKER8CFG_0_BASEADDR+(sel<<8);
	printf("baseaddr=%x\n", base_addr);
	//printf("")
	Xil_Out32(base_addr+0x0004, (net_hdr_ptr->cfg.dst_mac_h));
	Xil_Out32(base_addr+0x0008, (net_hdr_ptr->cfg.dst_mac_l));

	Xil_Out32(base_addr+0x000c, (net_hdr_ptr->cfg.src_mac_h));
	Xil_Out32(base_addr+0x0010, (net_hdr_ptr->cfg.src_mac_l));

	Xil_Out32(base_addr+0x0014, (net_hdr_ptr->cfg.dst_ip));
	Xil_Out32(base_addr+0x0018, (net_hdr_ptr->cfg.src_ip));

	Xil_Out32(base_addr+0x001c, htons(net_hdr_ptr->cfg.dst_port));
	Xil_Out32(base_addr+0x0020, htons(net_hdr_ptr->cfg.src_port));

	printf("dst mac: %08x %08x\n", (net_hdr_ptr->cfg.dst_mac_h), (net_hdr_ptr->cfg.dst_mac_l));

	struct SetNetHdrReply reply={.msg_type=0xff00000a, .msg_id=msg_id};
	lwip_sendto(sock, (void*) &reply, sizeof(reply), 0, (const struct sockaddr*)saddr, sizeof(*saddr));
}

void get_net_hdr(const struct sockaddr_in* saddr, char* recv_buf, int sock){
	u32_t msg_id=*(u32_t*)(recv_buf+4);
	struct GetNetHdrReply reply={.msg_type=0xff00000b, .msg_id=msg_id, .nports=8};
	for(int sel=0;sel<8;++sel){
		u32_t base_addr=XPAR_MKRFDCPACKER8CFG_0_BASEADDR+(sel<<8);
		printf("base addr=%x \n", base_addr);
		printf("dst mac: %x %x\n", Xil_In32(base_addr+0x0004), Xil_In32(base_addr+0x0008));
		reply.cfgs[sel].dst_mac_h=(Xil_In32(base_addr+0x0004));
		reply.cfgs[sel].dst_mac_l=(Xil_In32(base_addr+0x0008));
		reply.cfgs[sel].src_mac_h=(Xil_In32(base_addr+0x000c));
		reply.cfgs[sel].src_mac_l=(Xil_In32(base_addr+0x0010));

		reply.cfgs[sel].dst_ip=(Xil_In32(base_addr+0x0014));
		reply.cfgs[sel].src_ip=(Xil_In32(base_addr+0x0018));

		reply.cfgs[sel].dst_port=ntohs(Xil_In32(base_addr+0x001c));
		reply.cfgs[sel].src_port=ntohs(Xil_In32(base_addr+0x0020));
	}

	lwip_sendto(sock, (void*) &reply, sizeof(reply), 0, (const struct sockaddr*)saddr, sizeof(*saddr));
}


void udp_server_thread()
{
	int sock;
	struct sockaddr_in address;
	struct sockaddr_in saddr;
	int RECV_BUF_SIZE = 2048;
	char recv_buf[RECV_BUF_SIZE];
	socklen_t fromlen;
	

	memset(&address, 0, sizeof(address));

	if ((sock = lwip_socket(AF_INET, SOCK_DGRAM, 0)) < 0)
		return;

	address.sin_family = AF_INET;
	address.sin_port = htons(echo_port);
	address.sin_addr.s_addr = INADDR_ANY;

	if (lwip_bind(sock, (struct sockaddr *)&address, sizeof (address)) < 0)
		return;

	
	while(1){
		xil_printf("waiting...\n");
		ssize_t received_len=lwip_recvfrom(sock, recv_buf, RECV_BUF_SIZE, 0, (struct sockaddr *)&saddr, &fromlen);
		xil_printf("received %d bytes\n", received_len);
		print_addr(&saddr);
		uint32_t msg_type=*((uint32_t*)&recv_buf[0]);
		printf("msg type: %x\n", msg_type);
		//lwip_sendto(sock, const void *data, size_t size, int flags, const struct sockaddr *to, socklen_t tolen)
		switch(msg_type){
			case 0x00000001:{
				printf("query\n");
				query_handler(&saddr, recv_buf, sock);
				break;
			}
			case 0x00000002:{
				printf("sync\n");
				sync_handler(&saddr, recv_buf, sock);
				break;
			}
			case 0x00000105:{
				printf("start\n");
				stream_start_handler(&saddr, recv_buf, sock);
				break;
			}
			case 0x00000205:{
				printf("stop\n");
				stream_stop_handler(&saddr, recv_buf, sock);
				break;
			}
			case 0x0000000a:{
				printf("settting net header\n");
				set_net_hdr(&saddr, recv_buf, sock);
				break;
			}
			case 0x00000000b:{
				printf("querying gbe cfg\n");
				get_net_hdr(&saddr, recv_buf, sock);
				break;
			}
			case 0x0000000c:{
				printf("Init clock\n");
				setclk_handler(&saddr, recv_buf, sock);
				break;
			}
			case 0x00000006:{
				printf("bit shift\n");
				bitshift_handler(&saddr, recv_buf, sock);
				break;
			}
			default: {
				printf("invalid\n");
				invalid_msg_handler(&saddr, recv_buf, sock);
				break;
			}
		}
	}
	

	
	xil_printf("Maximum number of connections reached, No further connections will be accepted\r\n");
	vTaskSuspend(NULL);
}
