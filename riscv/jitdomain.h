// See LICENSE for license details.

#ifndef _RISCV_JITDOMAIN_H
#define _RISCV_JITDOMAIN_H

#define DOMAIN_CFI_FAULT(subcode) ({ \
    STATE.dcause->write(subcode); \
    throw trap_domain_cfi(pc); \
  })

// Implicit DRS accesses: an access fault becomes a domain CFI fault (DRS)
#define DRS_ACCESS(...) do { \
    try { __VA_ARGS__; } \
    catch (trap_load_access_fault&) { DOMAIN_CFI_FAULT(DCAUSE_DRS); } \
    catch (trap_store_access_fault&) { DOMAIN_CFI_FAULT(DCAUSE_DRS); } \
    catch (trap_domain_access_fault&) { DOMAIN_CFI_FAULT(DCAUSE_DRS); } \
  } while (0)

// DRS records are 8 bytes, {dom[2:0], pc[60:0]}, growing downward
#define DRS_SP() ({ \
    reg_t drs_sp = STATE.dsp->read(); \
    if (drs_sp % 8 != 0) \
      DOMAIN_CFI_FAULT(DCAUSE_DRS); \
    drs_sp; \
  })

#define DRS_RECORD_PC_BITS 61
#define DRS_RECORD(pc, dom) \
  ((reg_t(dom) << DRS_RECORD_PC_BITS) | ((pc) & ((reg_t(1) << DRS_RECORD_PC_BITS) - 1)))
#define DRS_RECORD_PC(rec) \
  reg_t(sreg_t((rec) << (64 - DRS_RECORD_PC_BITS)) >> (64 - DRS_RECORD_PC_BITS))
#define DRS_RECORD_DOM(rec) ((rec) >> DRS_RECORD_PC_BITS)

#endif
