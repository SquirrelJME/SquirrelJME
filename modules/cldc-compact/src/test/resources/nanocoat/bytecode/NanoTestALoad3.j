; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestALoad3
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .str_kind "expectedString" "string3"
	.end .annotation
.end .annotation_attr

; I do wish this was shorter and with line continuations, however
; unfortunately it has to be this way
.method public static mip(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)Ljava/lang/String;
.limit stack 2
; Load a specific index
	aload_3
	
; Return that index
	areturn
.end method

.method public static main([Ljava/lang/String;)V
.limit stack 7
; Simplest way to test this is via an invokestatic
	ldc "string0"
	ldc "string1"
	ldc "string2"
	ldc "string3"
	invokestatic nanocoat/bytecode/NanoTestALoad3/mip(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)Ljava/lang/String;
	
; Give the result
	invokestatic nano/NanoShelf/result(Ljava/lang/String;)V

; Done
	return
.end method
