; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestANewArray
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .arr_kind "expectedStrings"
; Note that annotations need to have values, NanoTests alias null for
; the actual true null value here
			.elem .str_kind "" "null"
			.elem .str_kind "" "null"
			.elem .str_kind "" "null"
		.end .arr_elem
	.end .annotation
.end .annotation_attr

.method public static main([Ljava/lang/String;)V
.limit stack 2
.limit stack 5
; Setup base array
	ldc 3
	anewarray java/lang/String
	
; This should result in an uninitialized array
	invokestatic nano/NanoShelf/result([Ljava/lang/String;)V
	return
.end method
