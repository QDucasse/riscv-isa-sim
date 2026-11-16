#include "jitdomain.h"

require_extension(EXT_XJITDOMAIN);
reg_t drs_sp = DRS_SP();
reg_t record = 0;
DRS_ACCESS(record = MMU.load<uint64_t>(drs_sp, {.dom_drs=true}));
const reg_t ret_pc = DRS_RECORD_PC(record), ret_dom = DRS_RECORD_DOM(record);
if (ret_dom >= JITDOMAIN_NDOMS)
  DOMAIN_CFI_FAULT(DCAUSE_DRS);
set_pc(ret_pc);
STATE.dsp->write(drs_sp + 8);
p->set_dom_state(ret_dom, STATE.dpend);
serialize();
