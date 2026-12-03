; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestIfIcmpGt
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .int_kind "expectedInteger" 6
	.end .annotation
.end .annotation_attr

.method public static main([Ljava/lang/String;)V
.limit stack 7
; Two numbers that meet the condition
	ldc 43
	ldc 42
	
; Perform the check
	if_icmpgt aMatched
	ldc 1
	goto aSkip
aMatched:
	ldc 2
aSkip:

; Two numbers that do not
	ldc -128
	ldc 128
	
; Perform the check
	if_icmpgt bMatched
	ldc 4
	goto bSkip
bMatched:
	ldc 8
bSkip:
	
; Add the two numbers
	iadd
	invokestatic nano/NanoShelf/result(I)V
	return
.end method
