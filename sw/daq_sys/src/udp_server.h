#ifndef UDP_SERVER_H
#define UDP_SERVER_H
#include <arch/cc.h>

struct InvalidMsg{
    u32_t msg_type;
    u32_t msg_id;
    u32_t err_code;
    u32_t len;
    char desc[255];
};

struct SetClk{
    u32_t msg_type;
    u32_t msg_id;
    u32_t clk_src;
    u32_t pps_src;
};

struct SetClkReply{
    u32_t msg_type;
    u32_t msg_id;
    u32_t clk_state;
};

struct BitShift{
    u32_t msg_type; 
    u32_t msg_id; 
    u32_t shift_bits;
};

struct BitShiftReply{
    u32_t msg_type; 
    u32_t msg_id;
};

struct Query{
    u32_t msg_type;
    u32_t msg_id;
};

struct QueryReply{
    u32_t msg_type;
    u32_t msg_id;
    u32_t fw_ver;
    u32_t tick_cnt1;
    u32_t tick_cnt2;
    u32_t trans_state;
    u32_t locked;
    u32_t magic;
    u32_t rfdc_restart_cnt;
};


struct Sync{
    u32_t msg_type;
    u32_t msg_id;
};

struct SyncReply{
    u32_t msg_type;
    u32_t msg_id;
};

struct StreamStart{
    u32_t msg_type;
    u32_t msg_id;
};

struct StreamStartReply{
    u32_t msg_type;
    u32_t msg_id;
};


struct StreamStop{
    u32_t msg_type;
    u32_t msg_id;
};

struct StreamStopReply{
    u32_t msg_type;
    u32_t msg_id;
};

struct CGbeCfg{
    u32_t dst_mac_h;
    u32_t dst_mac_l;
    
    u32_t src_mac_h;
    u32_t src_mac_l;

    u32_t dst_ip;
    u32_t src_ip;

    u32_t dst_port;
    u32_t src_port;
};

struct SetNetHdr{
    u32_t msg_type;
    u32_t msg_id;

    u32_t port_id;
    
    struct CGbeCfg cfg;
};

struct SetNetHdrReply{
    u32_t msg_type;
    u32_t msg_id;
};


struct GetNetHdr{
    u32_t msg_type;
    u32_t msg_id;    
};

struct GetNetHdrReply{
    u32_t msg_type; 
    u32_t msg_id;
    u32_t nports;
    struct CGbeCfg cfgs[8];
};

#endif