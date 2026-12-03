; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestArrayLength
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .int_kind "expectedInteger" 5
	.end .annotation
.end .annotation_attr

.method public static main([Ljava/lang/String;)V
.limit stack 5
; Grab an array
	iconst_5
	invokestatic nano/NanoShelf/makeArrayString(I)[Ljava/lang/String;
	
; Try getting the length of it
	arraylength
	
; Should be what we requested
	invokestatic nano/NanoShelf/result(I)V
	return
.end method
