; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestIReturn
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .int_kind "expectedInteger" 1234
	.end .annotation
.end .annotation_attr

.method public static mip()I
.limit stack 2
; Just return the value
	ldc 1234
	ireturn
.end method

.method public static main([Ljava/lang/String;)V
.limit stack 2
; Simplest way to test this is with a method call
	invokestatic nanocoat/bytecode/NanoTestIReturn/mip()I

; Give the returned result
	invokestatic nano/NanoShelf/result(I)V
	return
.end method
