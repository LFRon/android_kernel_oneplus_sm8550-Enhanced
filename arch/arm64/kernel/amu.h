/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef __ASM_AMU_H
#define __ASM_AMU_H

#include <asm/cputype.h>

/*
 * Cortex-A715 (erratum 2738462) and Cortex-A720 (erratum 2738461):
 * AMEVCNTR00, the AMU core cycle counter, may keep incrementing while the
 * core remains in WFE with the clocks enabled.  Treat the counter as
 * unavailable on the affected revisions.
 *
 * This is deliberately a runtime MIDR check rather than an arm64 cpucap:
 * adding a cpucap changes the exported cpu_hwcaps and cpu_hwcap_keys CRCs.
 * The helper is private to built-in arm64 kernel code.
 */
static inline bool arm64_amu_corecnt_broken(void)
{
#ifdef CONFIG_ARM64_ERRATUM_2738461
	u32 midr = read_cpuid_id();
	u32 variant = MIDR_VARIANT(midr);
	u32 revision = MIDR_REVISION(midr);

	if (MIDR_IMPLEMENTOR(midr) != ARM_CPU_IMP_ARM)
		return false;

	switch (MIDR_PARTNUM(midr)) {
	case ARM_CPU_PART_CORTEX_A715:
		/* r0p0 - r1p3 */
		if (variant < 1)
			return true;
		return variant == 1 && revision <= 3;
	case ARM_CPU_PART_CORTEX_A720:
		/* r0p0 - r0p1 */
		return variant == 0 && revision <= 1;
	default:
		return false;
	}
#else
	return false;
#endif
}

#endif /* __ASM_AMU_H */
