; -*- Mode: Jasmin; indent-tabs-mode: t; tab-width: 4 -*-
; ---------------------------------------------------------------------------
; Multi-Phasic Applications: SquirrelJME
;     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
; ---------------------------------------------------------------------------
; SquirrelJME is under the Mozilla Public License Version 2.0.
; See license.mkd for licensing and copyright information.
; ---------------------------------------------------------------------------

.class public nanocoat/bytecode/NanoTestAThrowMonitor
.super java/lang/Object

.runtime_visible_annotation
	.annotation "Lnano/NanoDetails;"
		.elem .int_kind "expectedInteger" 1
	.end .annotation
.end .annotation_attr

.method public static blep()V
.limit stack 4
; Enter monitor
	ldc nanocoat/bytecode/NanoTestAThrowMonitor
	monitorenter

; Create new exception to toss
	new java/io/IOException
	dup
	invokenonvirtual java/io/IOException/<init>()V
	
; Toss it now
	athrow
.end method

.method public static main([Ljava/lang/String;)V
.limit stack 4
.catch java/io/IOException from catchIoException to noCatch using catch
catchIoException:
; Call the other static method
	invokestatic nanocoat/bytecode/NanoTestAThrowMonitor/blep()V
	goto noCatch
	
; Just drop the exception
catch:
	pop

; We must hold our own lock
	ldc nanocoat/bytecode/NanoTestAThrowMonitor
	dup
	invokestatic java/lang/Thread/holdsLock(Ljava/lang/Object;)Z
	
; Give the result
	invokestatic nano/NanoShelf/result(I)V
	
; Exit the monitor
	monitorexit
	
; Done
noCatch:
	return
.end method
