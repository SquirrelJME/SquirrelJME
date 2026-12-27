# ---------------------------------------------------------------------------
# SquirrelJME
#     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
# ---------------------------------------------------------------------------
# SquirrelJME is under the Mozilla Public License Version 2.0.
# See license.mkd for licensing and copyright information.
# ---------------------------------------------------------------------------

# Declare library
squirreljme_multilib_add_library(Core
	access.c
	boot.c
	bytecode.c
	bytecodeFast.c
	bytecodeFastStack.c
	bytecodeSlow.c
	bytecodeSlowConst.c
	bytecodeSlowFlow.c
	bytecodeSlowInvoke.c
	bytecodeSlowLocal.c
	bytecodeSlowMath.c
	bytecodeSlowRef.c
	bytecodeSlowStack.c
	classy.c
	classyAnnotation.c
	classyMethod.c
	classyUtil.c
	classyVm.c
	classyVmAssign.c
	classyVmClass.c
	classyVmFields.c
	classyVmMethods.c
	cleanup.c
	descriptor.c
	gfx.c
	instance.c
	instanceFieldAccess.c
	instanceInspect.c
	instanceOther.c
	instanceProxy.c
	jdwp.c
	jdwpComm.c
	jdwpLoop.c
	jdwpTcp.c
	loop.c
	misc.c
	mle.c
	mleAtomic.c
	mleAudio.c
	mleBucket.c
	mleDatagram.c
	mleDebug.c
	mleJarPackage.c
	mleMath.c
	mleMathAccel.c
	mleMidi.c
	mleNativeArchive.c
	mleObject.c
	mlePencil.c
	mlePencilFont.c
	mleReference.c
	mleReflection.c
	mleRuntime.c
	mleScritchUi.c
	mleScritchUiProxy.c
	mleSocket.c
	mleString.c
	mleTask.c
	mleTerminal.c
	mleThread.c
	mleType.c
	modelessStars.c
	nvm.c
	nvmAtomic.c
	rom.c
	romLibrary.c
	romLibraryZip.c
	romManifest.c
	romMeepSwm.c
	romSuite.c
	romSuiteZip.c
	snapshot.c
	stackMap.c
	stringPool.c
	task.c
	taskFrame.c
	taskFrameExcept.c
	taskOther.c
	taskSchedule.c
	taskStore.c
	taskThread.c
	taskThreadExcept.c
	tread.c
	vmConfig.c
	walk.c
	walkCoreDump.c
	walkCustom.c
	walkDebug.c)

# Include main headers
squirreljme_multilib_include_directories(Core PUBLIC
	"${CMAKE_SOURCE_DIR}/include")

# Core needs base to function
squirreljme_multilib_link_libraries_required(Core PUBLIC
	BaseStatic)

# The core library is rather important!
squirreljme_multilib_export(Core)
squirreljme_multilib_install(Core)

# Enable NPS snapshots?
if(SQUIRRELJME_ENABLE_NPS_SNAPSHOTS)
	squirreljme_multilib_compile_definitions(Core PUBLIC
		SQUIRRELJME_ENABLE_NPS_SNAPSHOTS=1)
endif()

