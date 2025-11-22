interface PpsCapturer;
    (*always_enabled,always_ready*)
    method Action sysref_in(Bit#(1) x);
    (*always_enabled,always_ready*)
    method Action pps_in(Bit#(1) x);
    (*always_enabled,always_ready*)
    method Bit#(1) pps_out();
endinterface


(*synthesize*)
module mkPpsCapturer(PpsCapturer);
    Reg#(Bit#(1)) pps_d1<-mkReg(0);
    Reg#(Bit#(1)) pps_d2<-mkReg(0);

    Reg#(Bit#(1)) sysref_d1<-mkReg(0);
    Reg#(Bit#(1)) sysref_d2<-mkReg(0);
    Reg#(UInt#(32)) clk_cnt<-mkReg(0);
    Reg#(UInt#(32)) clk_period<-mkReg(0);
    UInt#(32) half_clk_period=clk_period>>1;

    //Reg#(Bool) pps_rise<-mkReg(False);
    Bool pps_rise=(pps_d1==1 && pps_d2==0);
    //Bool sysref_rise= (sysref_d1==1) && (sysref_d2==0);
    Reg#(Bool) pps_risen<-mkReg(False);

    Reg#(Bit#(1)) pps_out_reg<-mkReg(0);

    rule count_clk;
        if(pps_rise) begin
            clk_cnt<=0;
            clk_period<=clk_cnt;
        end else begin
            clk_cnt<=clk_cnt+1;
        end
    endrule

    rule sysref_check;
        case ({sysref_d2, sysref_d1}) matches
            2'b01:begin
                $display("sysref d2 ",sysref_d2, " d1 ", sysref_d1);
                if (pps_rise || pps_risen)begin
                    pps_out_reg<=1;
                    pps_risen<=False;
                    $display("pps rise=", pps_rise, " pps_risen=", pps_risen);
                end
                else if (clk_cnt>=half_clk_period)
                begin
                    pps_out_reg<=0;
                end
            end
            default: begin
                if (pps_rise) begin
                    pps_risen<=True;
                end
            end            
        endcase
    endrule


    method Action pps_in(Bit#(1) x);
        pps_d1<=x;
        pps_d2<=pps_d1;
    endmethod

    method Action sysref_in(Bit#(1) x);
        sysref_d1<=x;
        sysref_d2<=sysref_d1;
    endmethod

    method Bit#(1) pps_out=pps_out_reg;
endmodule
