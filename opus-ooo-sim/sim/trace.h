/* Shared trace record format (16 bytes per dynamic instruction). */
#ifndef TRACE_H
#define TRACE_H
#include <stdint.h>

enum { C_ALU = 0, C_MUL, C_DIV, C_LD, C_ST, C_BR, C_JAL, C_JALR, C_OTHER, C_NCLS };

#define F_TAKEN 0x01   /* branch taken (jumps always set) */
#define F_CALL  0x02   /* jal/jalr writing ra/t0 */
#define F_RET   0x04   /* jalr x0, 0(ra) */
/* bits 4-5: log2(access size) for loads/stores */

typedef struct {
    uint32_t pc;
    uint32_t addr;     /* effective address (ld/st) or target (control flow) */
    uint8_t cls;
    uint8_t rd, rs1, rs2;  /* 0 = none */
    uint8_t flags;
    uint8_t pad[3];
} trec_t;

#endif
