; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestFALoad
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .float_kind "expectedFloat" 10.0
	.end .annotation
.end .annotation_attr

.method public static main([Ljava/lang/String;)V
.limit stack 12
.limit locals 12
; Grab an array
	iconst_5
	invokestatic nano/NanoShelf/makeArrayFloat(I)[F
	astore 7
	
; Read all values from it
	aload 7
	iconst_0
	faload
	
	aload 7
	iconst_1
	faload
	
	aload 7
	iconst_2
	faload
	
	aload 7
	iconst_3
	faload
	
	aload 7
	iconst_4
	faload
	
; Add them all together
	fadd
	fadd
	fadd
	fadd

; Result
	invokestatic nano/NanoShelf/result(F)V

; Done
	return
.end method
