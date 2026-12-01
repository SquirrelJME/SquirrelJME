; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestFReturn
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .float_kind "expectedFloat" 1234.0F
	.end .annotation
.end .annotation_attr

.method public static mip()F
.limit stack 2
; Just return the value
	ldc 1234.0F
	freturn
.end method

.method public static main([Ljava/lang/String;)V
.limit stack 2
; Simplest way to test this is with a method call
	invokestatic nanocoat/bytecode/NanoTestFReturn/mip()F

; Give the returned result
	invokestatic nano/NanoShelf/result(F)V
	return
.end method
