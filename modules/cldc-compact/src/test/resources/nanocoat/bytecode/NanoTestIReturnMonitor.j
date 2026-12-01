; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestIReturnMonitor
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .int_kind "expectedInteger" 1234
	.end .annotation
.end .annotation_attr

.method public synchronized static mip()I
.limit stack 12
; We must hold our own lock
	ldc nanocoat/bytecode/NanoTestIReturnMonitor
	invokestatic java/lang/Thread/holdsLock(Ljava/lang/Object;)Z
	
; If not, then throw some exception
	ifne holdsLock
	new java/lang/Error
	dup
	invokenonvirtual java/lang/Error/<init>()V
	athrow

holdsLock:
; Just return the value
	ldc 1234
	ireturn
.end method

.method public static main([Ljava/lang/String;)V
.limit stack 2
; Simplest way to test this is with a method call
	invokestatic nanocoat/bytecode/NanoTestIReturnMonitor/mip()I

; Give the returned result
	invokestatic nano/NanoShelf/result(I)V
	return
.end method
