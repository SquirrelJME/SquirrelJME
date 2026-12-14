; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestSwapVO
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .arr_kind "expectedStack"
			.elem .ann_kind ""
				.annotation "Lnano/NanoStack;"
					.elem .str_kind "stringValue" "string0"
				.end .annotation
			.end .annot_elem
			
			.elem .ann_kind ""
				.annotation "Lnano/NanoStack;"
					.elem .int_kind "intValue" 42
				.end .annotation
			.end .annot_elem
		.end .arr_elem
	.end .annotation
.end .annotation_attr

.method public static main([Ljava/lang/String;)V
.limit stack 2
; Load in values
	ldc 42
	ldc "string0"
	
; Swap them
	swap
	
; Push both to the stack
	invokestatic nano/NanoShelf/push(I)V
	invokestatic nano/NanoShelf/push(Ljava/lang/String;)V
	
; Done
	return
.end method
