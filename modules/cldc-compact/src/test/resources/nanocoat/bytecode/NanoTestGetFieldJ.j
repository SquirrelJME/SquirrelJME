; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestGetFieldJ
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .long_kind "expectedLong" 0.0L
	.end .annotation
.end .annotation_attr

; Note that quotes are significant
; Despite this being set, this needs to be ignored when loading the class
.field "boop" J = 12L

.method public static main([Ljava/lang/String;)V
.limit stack 6
; Make an instance of the object
	new nanocoat/bytecode/NanoTestGetFieldJ
	dup
	invokenonvirtual nanocoat/bytecode/NanoTestGetFieldJ/<init>()V
	
; Get the field value
	getfield nanocoat/bytecode/NanoTestGetFieldJ/boop J
	
; Give the result
	invokestatic nano/NanoShelf/result(J)V
	return
.end method
