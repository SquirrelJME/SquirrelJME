; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestNewArrayB
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .arr_kind "expectedBytes"
			.elem .byte_kind "" 0
			.elem .byte_kind "" 0
			.elem .byte_kind "" 0
		.end .arr_elem
	.end .annotation
.end .annotation_attr

.method public static main([Ljava/lang/String;)V
.limit stack 5
; Setup base array
	ldc 3
	newarray byte
	
; This should result in an uninitialized array
	invokestatic nano/NanoShelf/result([B)V
	return
.end method
