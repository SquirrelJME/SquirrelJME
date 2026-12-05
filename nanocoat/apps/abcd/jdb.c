/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

#include "sjme/debug.h"
#include "dispatch.h"

#pragma region(subCommandPrototypes)

sjme_abcd_command_declare(jdb_catch);
sjme_abcd_command_declare(jdb_class);
sjme_abcd_command_declare(jdb_classes);
sjme_abcd_command_declare(jdb_classpath);
sjme_abcd_command_declare(jdb_clear);
sjme_abcd_command_declare(jdb_connectors);
sjme_abcd_command_declare(jdb_cont);
sjme_abcd_command_declare(jdb_dbgtrace);
sjme_abcd_command_declare(jdb_disablegc);
sjme_abcd_command_declare(jdb_down);
sjme_abcd_command_declare(jdb_dump);
sjme_abcd_command_declare(jdb_enablegc);
sjme_abcd_command_declare(jdb_eval);
sjme_abcd_command_declare(jdb_exclude);
sjme_abcd_command_declare(jdb_exit);
sjme_abcd_command_declare(jdb_fields);
sjme_abcd_command_declare(jdb_help);
sjme_abcd_command_declare(jdb_ignore);
sjme_abcd_command_declare(jdb_interrupt);
sjme_abcd_command_declare(jdb_kill);
sjme_abcd_command_declare(jdb_list);
sjme_abcd_command_declare(jdb_locals);
sjme_abcd_command_declare(jdb_lock);
sjme_abcd_command_declare(jdb_methods);
sjme_abcd_command_declare(jdb_monitor);
sjme_abcd_command_declare(jdb_next);
sjme_abcd_command_declare(jdb_pop);
sjme_abcd_command_declare(jdb_print);
sjme_abcd_command_declare(jdb_read);
sjme_abcd_command_declare(jdb_redefine);
sjme_abcd_command_declare(jdb_reenter);
sjme_abcd_command_declare(jdb_resume);
sjme_abcd_command_declare(jdb_run);
sjme_abcd_command_declare(jdb_set);
sjme_abcd_command_declare(jdb_special_doublebang);
sjme_abcd_command_declare(jdb_special_hash);
sjme_abcd_command_declare(jdb_special_number);
sjme_abcd_command_declare(jdb_special_question);
sjme_abcd_command_declare(jdb_step);
sjme_abcd_command_declare(jdb_stepi);
sjme_abcd_command_declare(jdb_suspend);
sjme_abcd_command_declare(jdb_thread);
sjme_abcd_command_declare(jdb_threadgroup);
sjme_abcd_command_declare(jdb_threadgroups);
sjme_abcd_command_declare(jdb_threadlocks);
sjme_abcd_command_declare(jdb_threads);
sjme_abcd_command_declare(jdb_trace);
sjme_abcd_command_declare(jdb_unmonitor);
sjme_abcd_command_declare(jdb_untrace);
sjme_abcd_command_declare(jdb_up);
sjme_abcd_command_declare(jdb_use);
sjme_abcd_command_declare(jdb_version);
sjme_abcd_command_declare(jdb_watch);
sjme_abcd_command_declare(jdb_where);
sjme_abcd_command_declare(jdb_wherei);

#pragma endregion(subCommandPrototypes)

sjme_abcd_command_main_declare(jdb)
{
	sjme_todo("Impl?");
	return EXIT_FAILURE;
}

sjme_abcd_command_help_declare(jdb)
{
	sjme_todo("Impl?");
}
