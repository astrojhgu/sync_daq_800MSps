import AXI4_Lite_Slave::*;
import AXI4_Lite_Types::*;
import GetPut::*;
import StmtFSM::*;

interface ClkCnt;
    (*prefix="s_axi"*)
    interface AXI4_Lite_Slave_Rd_Fab#(12,32) rd_fab;
    (*prefix="s_axi"*)
    interface AXI4_Lite_Slave_Wr_Fab#(12,32) wr_fab;

    (*always_ready,always_enabled*)
    method Action gate(Bit#(1) g);
endinterface


(*synthesize*)
module mkClkCnt(ClkCnt);
    AXI4_Lite_Slave_Rd#(12,32) s_axi_rd<-mkAXI4_Lite_Slave_Rd(2);
    AXI4_Lite_Slave_Wr#(12,32) s_axi_wr<-mkAXI4_Lite_Slave_Wr(2);

    Reg#(Bit#(64)) cnt<-mkReg(0);
    Reg#(Bit#(64)) tmp_cnt<-mkReg(0);
    Reg#(Bit#(1)) gate_<-mkReg(0);
    Reg#(Bit#(1)) old_gate_<-mkReg(0);
    Reg#(Bit#(12)) rd_addr<-mkReg(0);

    rule tick;
        if(gate_==1'h1&&old_gate_==1'h0) begin
            cnt<=tmp_cnt+1;
            tmp_cnt<=0;
        end
        else begin            
            tmp_cnt<=tmp_cnt+1;
        end
        old_gate_<=gate_;
    endrule

    mkAutoFSM(seq
        while(True)seq

            action
                let rq<-s_axi_rd.request.get();
                rd_addr<=rq.addr;
            endaction

            if(rd_addr==12'h00)
                action
                let rp=AXI4_Lite_Read_Rs_Pkg{
                    data:cnt[31:0],
                    resp: OKAY
                };
                s_axi_rd.response.put(rp);
                endaction
            else if(rd_addr==12'h04)
                action
                let rp=AXI4_Lite_Read_Rs_Pkg{
                    data:cnt[63:32],
                    resp: OKAY
                };
                s_axi_rd.response.put(rp);
                endaction  
            else if(rd_addr==12'h08)
                action
                    let rp=AXI4_Lite_Read_Rs_Pkg{
                    data:tmp_cnt[31:0],
                    resp: OKAY
                };
                s_axi_rd.response.put(rp);
                endaction
            else if(rd_addr==12'h12)
                action
                    let rp=AXI4_Lite_Read_Rs_Pkg{
                    data:tmp_cnt[63:32],
                    resp: OKAY
                };
                s_axi_rd.response.put(rp);
                endaction
            else
                action
                    let rp=AXI4_Lite_Read_Rs_Pkg{
                        data:32'hdeadbeaf,
                        resp: OKAY
                    };
                    s_axi_rd.response.put(rp);
                endaction
        endseq
    endseq);

    method Action gate(Bit#(1) g);
        gate_<=g;
    endmethod

    interface rd_fab=s_axi_rd.fab;
    interface wr_fab=s_axi_wr.fab;
endmodule
