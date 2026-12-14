; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestLALoad
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .long_kind "expectedLong" 10L
	.end .annotation
.end .annotation_attr

.method public static main([Ljava/lang/String;)V
.limit stack 12
.limit locals 12
; Grab an array
	iconst_5
	invokestatic nano/NanoShelf/makeArrayLong(I)[J
	astore 7
	
; Read all values from it
	aload 7
	iconst_0
	laload
	
	aload 7
	iconst_1
	laload
	
	aload 7
	iconst_2
	laload
	
	aload 7
	iconst_3
	laload
	
	aload 7
	iconst_4
	laload
	
; Add them all together
	ladd
	ladd
	ladd
	ladd

; Result
	invokestatic nano/NanoShelf/result(J)V

; Done
	return
.end method
