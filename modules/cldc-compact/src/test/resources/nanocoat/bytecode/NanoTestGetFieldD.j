; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestGetFieldD
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .doub_kind "expectedDouble" 0.0D
	.end .annotation
.end .annotation_attr

; Note that quotes are significant
; Despite this being set, this needs to be ignored when loading the class
.field "boop" D = 12.0D

.method public static main([Ljava/lang/String;)V
.limit stack 6
; Make an instance of the object
	new nanocoat/bytecode/NanoTestGetFieldD
	dup
	invokenonvirtual nanocoat/bytecode/NanoTestGetFieldD/<init>()V
	
; Get the field value
	getfield nanocoat/bytecode/NanoTestGetFieldD/boop D
	
; Give the result
	invokestatic nano/NanoShelf/result(D)V
	return
.end method
