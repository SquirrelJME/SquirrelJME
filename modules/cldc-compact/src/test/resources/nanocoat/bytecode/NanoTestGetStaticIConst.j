; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestGetStaticIConst
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .int_kind "expectedInteger" 12
	.end .annotation
.end .annotation_attr

; Note that quotes are significant
.field static final "boop" I = 12

.method public static main([Ljava/lang/String;)V
.limit stack 6
; Get the static field value
	getstatic nanocoat/bytecode/NanoTestGetStaticIConst/boop I
	
; Give the result
	invokestatic nano/NanoShelf/result(I)V
	return
.end method
