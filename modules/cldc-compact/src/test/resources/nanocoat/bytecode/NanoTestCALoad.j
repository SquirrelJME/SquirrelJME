; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestCALoad
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .int_kind "expectedInteger" 10
	.end .annotation
.end .annotation_attr

.method public static main([Ljava/lang/String;)V
.limit stack 12
.limit locals 12
; Grab an array
	iconst_5
	invokestatic nano/NanoShelf/makeArrayChar(I)[C
	astore 7
	
; Read all values from it
	aload 7
	iconst_0
	caload
	
	aload 7
	iconst_1
	caload
	
	aload 7
	iconst_2
	caload
	
	aload 7
	iconst_3
	caload
	
	aload 7
	iconst_4
	caload
	
; Add them all together
	iadd
	iadd
	iadd
	iadd

; Result
	invokestatic nano/NanoShelf/result(I)V

; Done
	return
.end method
