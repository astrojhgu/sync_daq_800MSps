# 顶层模块名
TOP     = mkTop
BSC     = bsc
SRC     = Top.bsv RfdcPacker.bsv FakeSrc.bsv AXISink.bsv NetResponder.bsv AXISGate.bsv PpsCapturer.bsv ClkCnt.bsv Truncater.bsv

LIB_PATH = $(HOME)/src/

# 搜索路径（含BlueAXI、BlueLib等）
BSCPATH = -p "+:$(LIB_PATH)/BlueAXI/src:$(LIB_PATH)/BlueLib/src:$(LIB_PATH)/BlueUtils"

# 输出目录
OUTDIR  = build

# VCD 文件
VCD     = dump.vcd

# 默认目标：生成 Verilog
all: verilog

# 生成 Verilog
verilog: $(OUTDIR)/$(TOP).v

$(OUTDIR)/$(TOP).v: $(SRC)
	mkdir -p $(OUTDIR)
	$(BSC) -verilog -u -g $(TOP) $(BSCPATH) -vdir $(OUTDIR) -bdir $(OUTDIR) Top.bsv

copy_file:
	cp -v build/mkAXISGate_40bitx8.v build/mkRfdcPacker8Cfg.v build/mkRfdcPacker8.v build/mkClkCnt.v build/mkPpsCapturer.v build/mkTruncaterArray_16_to_8_w5x8.v ../sync_daq_800MSps.srcs/sources_1

# 生成 Bluesim 仿真可执行文件
sim: $(SRC)
	mkdir -p $(OUTDIR)
	$(BSC) -sim -u -g $(TOP) $(BSCPATH) -bdir $(OUTDIR) -simdir $(OUTDIR) Top.bsv
	$(BSC) -sim -e $(TOP) -o $(OUTDIR)/sim -bdir $(OUTDIR) -simdir $(OUTDIR)

# 运行仿真并生成 VCD 波形
run: sim
	cd $(OUTDIR) && ./sim +bsim_vcd=$(VCD)

# 打开 gtkwave
wave: $(OUTDIR)/$(VCD)
	gtkwave $(OUTDIR)/$(VCD)

# 清理
clean:
	rm -rf $(OUTDIR)
