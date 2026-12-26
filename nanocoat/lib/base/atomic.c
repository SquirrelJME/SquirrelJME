/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

/* ReSharper disable CppUnusedIncludeDirective */

#include "sjme/atomic.h"
#include "sjme/debug.h"

/* clang-format off */ /* @formatter:off */
/* ------------------------------------------------------------------------ */

#define sjme_atomic_type sjme_jint
#include "sjme/atomicTemplateC.h" /* NOLINT */

#if !defined(SJME_CONFIG_HAS_NO_JLONG_ATOMIC)
#define sjme_atomic_type sjme_jlongNative
#include "sjme/atomicTemplateC.h" /* NOLINT */
#endif

#define sjme_atomic_type sjme_juint
#include "sjme/atomicTemplateC.h" /* NOLINT */

#define sjme_atomic_type sjme_lpstr
#include "sjme/atomicTemplateC.h" /* NOLINT */

#define sjme_atomic_type sjme_lpcstr
#include "sjme/atomicTemplateC.h" /* NOLINT */

#define sjme_atomic_type sjme_jobject
#include "sjme/atomicTemplateC.h" /* NOLINT */

#define sjme_atomic_type sjme_jarray
#include "sjme/atomicTemplateC.h" /* NOLINT */

#define sjme_atomic_type sjme_jclass
#include "sjme/atomicTemplateC.h" /* NOLINT */

#define sjme_atomic_type sjme_pointer
#include "sjme/atomicTemplateC.h" /* NOLINT */

#define sjme_atomic_type sjme_intPointer
#include "sjme/atomicTemplateC.h" /* NOLINT */

#define sjme_atomic_type sjme_charSeq
#include "sjme/atomicTemplateC.h" /* NOLINT */

/* ------------------------------------------------------------------------ */
/* clang-format on */ /* @formatter:on */

#if defined(SJME_CONFIG_HAS_ATOMIC_VOLATILE)
void sjme_atomic_interruptsDisable(void)
{
#if defined(SJME_CONFIG_HAS_OS_BAREMETAL) && \
	defined(SJME_CONFIG_HAS_ASM)
	#if defined(SJME_CONFIG_HAS_ARCH_IA16) || \
		defined(SJME_CONFIG_HAS_ARCH_IA32)
		sjme_asm(cli);
	#else
		/* Just force a memory barrier. */
		sjme_atomic_heavy();
	#endif
#else
	/* Just force a memory barrier. */
	sjme_atomic_heavy();
#endif
}

void sjme_atomic_interruptsEnable(void)
{
#if defined(SJME_CONFIG_HAS_OS_BAREMETAL) && \
	defined(SJME_CONFIG_HAS_ASM)
	#if defined(SJME_CONFIG_HAS_ARCH_IA16) || \
		defined(SJME_CONFIG_HAS_ARCH_IA32)
		sjme_asm(sti);
	#else
		/* Just force a memory barrier. */
		sjme_atomic_heavy();
	#endif
#else
	/* Just force a memory barrier. */
	sjme_atomic_heavy();
#endif
}
#endif
