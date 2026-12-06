; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestGetFieldNull
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .str_kind "thrown" "Ljava/lang/NullPointerException;"
	.end .annotation
.end .annotation_attr

; The quote is significant
.field "boop" I

.method public static main([Ljava/lang/String;)V
.limit stack 2
; Try to get from a null object
	aconst_null
	getfield nanocoat/bytecode/NanoTestGetFieldNull/boop I
	
; This should not be reached
	return
.end method
