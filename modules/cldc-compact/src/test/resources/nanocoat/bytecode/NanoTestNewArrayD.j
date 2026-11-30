; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestNewArrayD
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .arr_kind "expectedDoubles"
			.elem .doub_kind "" 0.0D
			.elem .doub_kind "" 0.0D
			.elem .doub_kind "" 0.0D
		.end .arr_elem
	.end .annotation
.end .annotation_attr

.method public static main([Ljava/lang/String;)V
.limit stack 5
; Setup base array
	ldc 3
	newarray double
	
; This should result in an uninitialized array
	invokestatic nano/NanoShelf/result([D)V
	return
.end method
