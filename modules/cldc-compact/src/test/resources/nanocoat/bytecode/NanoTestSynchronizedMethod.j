; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestSynchronizedMethod
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .int_kind "expectedInteger" 3
	.end .annotation
.end .annotation_attr

.method public synchronized static mip()I
.limit stack 8
; We must hold our own lock
	ldc nanocoat/bytecode/NanoTestSynchronizedMethod
	invokestatic java/lang/Thread/holdsLock(Ljava/lang/Object;)Z
	
; If not, return zero
	ifne holdsLock
	iconst_0
	ireturn

; Otherwise return value to be added
holdsLock:
	iconst_1
	ireturn
.end method 

.method public static main([Ljava/lang/String;)V
.limit stack 8
; Call static method which should check that it is in the lock
	invokestatic nanocoat/bytecode/NanoTestSynchronizedMethod/mip()I
	
; Check to see if we hold the lock, we should not
	ldc nanocoat/bytecode/NanoTestSynchronizedMethod
	invokestatic java/lang/Thread/holdsLock(Ljava/lang/Object;)Z
	
; If not, we consider that success
	ifne holdsLock
	iconst_2
	goto calcResult

; Otherwise that is bad
holdsLock:
	iconst_0
	
; The result is effectively a bit field, so we know exactly which part has
; failed
calcResult:
	iadd
	invokestatic nano/NanoShelf/result(I)V
	return
.end method
