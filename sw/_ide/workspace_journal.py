# 2025-11-22T23:21:36.198650
import vitis

client = vitis.create_client()
client.set_workspace(path="sw")

comp = client.get_component(name="daq_sys")
status = comp.clean()

platform = client.get_component(name="platform")
status = platform.update_hw(hw_design = "$COMPONENT_LOCATION/../../sync_daq_800MSps/top_design_wrapper.xsa")

status = platform.build()

status = comp.clean()

status = platform.build()

client.delete_component(name="platform")

vitis.dispose()

