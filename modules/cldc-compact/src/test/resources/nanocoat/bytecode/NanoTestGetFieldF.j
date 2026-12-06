; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestGetFieldF
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .float_kind "expectedFloat" 0.0
	.end .annotation
.end .annotation_attr

; Note that quotes are significant
; Despite this being set, this needs to be ignored when loading the class
.field "boop" F = 12.0

.method public static main([Ljava/lang/String;)V
.limit stack 6
; Make an instance of the object
	new nanocoat/bytecode/NanoTestGetFieldF
	dup
	invokenonvirtual nanocoat/bytecode/NanoTestGetFieldF/<init>()V
	
; Get the field value
	getfield nanocoat/bytecode/NanoTestGetFieldF/boop F
	
; Give the result
	invokestatic nano/NanoShelf/result(F)V
	return
.end method
