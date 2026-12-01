; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestLReturn
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .long_kind "expectedLong" 1234L
	.end .annotation
.end .annotation_attr

.method public static mip()J
.limit stack 8
; Just return the value
	ldc2_w 1234L
	lreturn
.end method

.method public static main([Ljava/lang/String;)V
.limit stack 8
; Simplest way to test this is with a method call
	invokestatic nanocoat/bytecode/NanoTestLReturn/mip()J

; Give the returned result
	invokestatic nano/NanoShelf/result(J)V
	return
.end method
