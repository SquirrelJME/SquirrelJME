; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestDALoad
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .doub_kind "expectedDouble" 10.0D
	.end .annotation
.end .annotation_attr

.method public static main([Ljava/lang/String;)V
.limit stack 12
.limit locals 12
; Grab an array
	iconst_5
	invokestatic nano/NanoShelf/makeArrayDouble(I)[D
	astore 7
	
; Read all values from it
	aload 7
	iconst_0
	daload
	
	aload 7
	iconst_1
	daload
	
	aload 7
	iconst_2
	daload
	
	aload 7
	iconst_3
	daload
	
	aload 7
	iconst_4
	daload
	
; Add them all together
	dadd
	dadd
	dadd
	dadd

; Result
	invokestatic nano/NanoShelf/result(D)V

; Done
	return
.end method
