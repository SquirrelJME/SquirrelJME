; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestAReturnMonitor
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .str_kind "expectedString" "string0"
	.end .annotation
.end .annotation_attr

.method public synchronized static mip()Ljava/lang/String;
.limit stack 12
; We must hold our own lock
	ldc nanocoat/bytecode/NanoTestAReturnMonitor
	invokestatic java/lang/Thread/holdsLock(Ljava/lang/Object;)Z
	
; If not, then throw some exception
	ifne holdsLock
	new java/lang/Error
	dup
	invokenonvirtual java/lang/Error/<init>()V
	athrow

holdsLock:
; Just return the value
	ldc "string0"
	areturn
.end method

.method public static main([Ljava/lang/String;)V
.limit stack 2
; Simplest way to test this is with a method call
	invokestatic nanocoat/bytecode/NanoTestAReturnMonitor/mip()Ljava/lang/String;

; Give the returned result
	invokestatic nano/NanoShelf/result(Ljava/lang/String;)V
	return
.end method
