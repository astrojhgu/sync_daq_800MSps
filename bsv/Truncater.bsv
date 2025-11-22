import AXI4_Stream::*;
import Vector::*;
import StmtFSM::*;
import FIFO::*;
import GetPut::*;

interface Truncater#(numeric type bw_per_sample_input, numeric type bw_per_sample_output, numeric type sample_per_tick);
    interface AXI4_Stream_Rd_Fab#(TMul#(bw_per_sample_input, sample_per_tick), 0) s_axis_fab;
    interface AXI4_Stream_Wr_Fab#(TMul#(bw_per_sample_output, sample_per_tick), 0) m_axis_fab;

    (*always_enabled, always_ready*)
    method Action lsb_bit_idx(UInt#(4) s);
endinterface

module mkTruncater(Truncater#(bw_per_sample_input, bw_per_sample_output, sample_per_tick))
    provisos(
        Div#(TMul#(bw_per_sample_output, sample_per_tick), 8, TDiv#(TMul#(sample_per_tick, bw_per_sample_output), 8))
    )
    ;
    AXI4_Stream_Wr#(TMul#(bw_per_sample_output, sample_per_tick), 0) m_axis<-mkAXI4_Stream_Wr(2);
    AXI4_Stream_Rd#(TMul#(bw_per_sample_input, sample_per_tick), 0) s_axis<-mkAXI4_Stream_Rd(2);
    FIFO#(Vector#(sample_per_tick, Bit#(bw_per_sample_output))) fifo<-mkSizedFIFO(2);
    
    Reg#(UInt#(4)) _lsb_bit_idx<-mkReg(0);

    function Bit#(bw_per_sample_output) truncate1(Bit#(bw_per_sample_input) x, UInt#(4) s);
        return x[s+fromInteger(valueOf(bw_per_sample_output)-1):s];
    endfunction

    function Vector#(sample_per_tick, Bit#(bw_per_sample_output)) truncaten(Vector#(sample_per_tick, Bit#(bw_per_sample_input)) x, UInt#(4) s);
        function Bit#(bw_per_sample_output) tc1(Bit#(bw_per_sample_input) x1);
            return truncate1(x1, s);
        endfunction
        return map(tc1, x);
    endfunction

    rule recv;
        let input_pkg<-s_axis.pkg.get;
        Vector#(sample_per_tick, Bit#(bw_per_sample_input)) indata=unpack(input_pkg.data);
        fifo.enq(truncaten(indata, _lsb_bit_idx));
    endrule

    rule send;
        Bit#(TDiv#(TMul#(bw_per_sample_output, sample_per_tick), 8)) zeros=0;
        let ones=~zeros;
        fifo.deq;
        let output_pkg=AXI4_Stream_Pkg{
                data: pack(fifo.first),
                user: 0, 
                keep: ones,
                dest: 0,
                id: 0,
                last: False
            };
        m_axis.pkg.put(output_pkg);
    endrule
    


    interface s_axis_fab=s_axis.fab;
    interface m_axis_fab=m_axis.fab;

    method Action lsb_bit_idx(UInt#(4) s);
        if(s <= fromInteger(valueOf(bw_per_sample_input)-valueOf(bw_per_sample_output))) begin
            _lsb_bit_idx<=s;
        end else begin
            _lsb_bit_idx<=fromInteger(valueOf(bw_per_sample_input)-valueOf(bw_per_sample_output));
        end
    endmethod
endmodule




interface TruncaterArray#(numeric type bw_per_sample_input, numeric type bw_per_sample_output, numeric type sample_per_tick, numeric type nports);
    (* prefix="s_axis" *)
    interface Vector#(nports,AXI4_Stream_Rd_Fab#(TMul#(bw_per_sample_input, sample_per_tick), 0)) s_axis_fab;

    (* prefix="m_axis" *)
    interface Vector#(nports,AXI4_Stream_Wr_Fab#(TMul#(bw_per_sample_output, sample_per_tick), 0)) m_axis_fab;

    (*always_enabled, always_ready*)
    method Action lsb_bit_idx(UInt#(4) s);
endinterface

module mkTruncaterArray(TruncaterArray#(bw_per_sample_input, bw_per_sample_output, sample_per_tick, nports))
    provisos(Div#(TMul#(bw_per_sample_output, sample_per_tick), 8,
    TDiv#(TMul#(sample_per_tick, bw_per_sample_output), 8)));
    Vector#(nports, Truncater#(bw_per_sample_input, bw_per_sample_output, sample_per_tick)) tc<-replicateM(
        mkTruncater
    );

    function AXI4_Stream_Wr_Fab#(TMul#(bw_per_sample_output, sample_per_tick), 0) extract_wr_fab( Truncater#(bw_per_sample_input, bw_per_sample_output, sample_per_tick) tc1);
        return tc1.m_axis_fab;
    endfunction

    function AXI4_Stream_Rd_Fab#(TMul#(bw_per_sample_input, sample_per_tick), 0) extract_rd_fab( Truncater#(bw_per_sample_input, bw_per_sample_output, sample_per_tick) tc1);
        return tc1.s_axis_fab;
    endfunction

    interface m_axis_fab=map(extract_wr_fab, tc);
    interface s_axis_fab=map(extract_rd_fab, tc);

    method Action lsb_bit_idx(UInt#(4) s);
        for(Integer i=0;i!=valueOf(nports);i=i+1) begin
            tc[i].lsb_bit_idx(s);
        end
    endmethod
endmodule

(*synthesize*)
module mkTruncaterArray_16_to_8_w8x8(TruncaterArray#(16, 8, 8, 8));
    TruncaterArray#(16, 8, 8, 8) m <-mkTruncaterArray;
    return m;
endmodule

(*synthesize*)
module mkTruncaterArray_16_to_8_w5x8(TruncaterArray#(16, 8, 5, 8));
    TruncaterArray#(16, 8, 5, 8) m <-mkTruncaterArray;
    return m;
endmodule
