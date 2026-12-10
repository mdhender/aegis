//
// aegis - project change supervisor
// Copyright (C) 1991-1999, 2001-2009, 2011, 2012, 2014 Peter Miller
// Copyright (C) 2008, 2009 Walter Franzini
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 3 of the License, or (at
// your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
// General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program. If not, see <http://www.gnu.org/licenses/>.
//

#include <common/ac/assert.h>
#include <common/ac/stdio.h>
#include <common/ac/stdlib.h>

#include <common/progname.h>
#include <common/quit.h>
#include <common/sizeof.h>
#include <common/str_list.h>
#include <common/trace.h>
#include <libaegis/ael/change/files.h>
#include <libaegis/arglex/change.h>
#include <libaegis/arglex/project.h>
#include <libaegis/arglex2.h>
#include <libaegis/change/branch.h>
#include <libaegis/change/file.h>
#include <libaegis/change/identifier.h>
#include <libaegis/commit.h>
#include <libaegis/help.h>
#include <libaegis/lock.h>
#include <libaegis/log.h>
#include <libaegis/os.h>
#include <libaegis/project.h>
#include <libaegis/project/file.h>
#include <libaegis/search_path/base_get.h>
#include <libaegis/sub.h>
#include <libaegis/user.h>

#include <aegis/aermu.h>


//
// NAME
//      remove_file_undo_usage
//
// SYNOPSIS
//      void remove_file_undo_usage(void);
//
// DESCRIPTION
//      The remove_file_undo_usage function is used to
//      tell the user how to use the 'aegis -ReMove_file_Undo' command.
//

static void
remove_file_undo_usage(void)
{
    const char      *progname;

    progname = progname_get();
    fprintf
    (
        stderr,
        "usage: %s -ReMove_file_Undo <filename>... [ <option>... ]\n",
        progname
    );
    fprintf
    (
        stderr,
        "       %s -ReMove_file_Undo -List [ <option>... ]\n",
        progname
    );
    fprintf(stderr, "       %s -ReMove_file_Undo -Help\n", progname);
    quit(1);
}


//
// NAME
//      remove_file_undo_help
//
// SYNOPSIS
//      void remove_file_undo_help(void);
//
// DESCRIPTION
//      The remove_file_undo_help function is used to
//      describe the 'aegis -ReMove_file_undo' command to the user.
//

static void
remove_file_undo_help(void)
{
    help("aermu", remove_file_undo_usage);
}


//
// NAME
//      remove_file_undo_list
//
// SYNOPSIS
//      void remove_file_undo_list(void);
//
// DESCRIPTION
//      The remove_file_undo_list function is used to
//      list the file the user may wish to remove from the change
//      as a deletion.  All relevant change files are listed.
//

static void
remove_file_undo_list(void)
{
    trace(("%s\n{\n"s, __PRETTY_FUNCTION__));
    arglex();
    change_identifier cid;
    cid.command_line_parse_rest(remove_file_undo_usage);
    list_change_files(cid, 0);
    trace(("}\n"));
}


static int
candidate(fstate_src_ty *src)
{
    if (src->move)
        return 0;
    switch (src->action)
    {
    case file_action_remove:
        return 1;

    case file_action_create:
    case file_action_modify:
    case file_action_insulate:
    case file_action_transparent:
        break;
    }
    return 0;
}


//
// NAME
//      remove_undo_main
//
// SYNOPSIS
//      void remove_undo_main(void);
//
// DESCRIPTION
//      The remove_undo_main function is used to
//      remove a file from a change as a deletion.
//
//      The names of the relevant files are gleaned from the command line.
//

static void
remove_file_undo_main(void)
{
    trace(("%s\n{\n"s, __PRETTY_FUNCTION__));
    change_identifier cid;
    string_ty       *s1;
    string_ty       *s2;
    size_t          j;
    size_t          k;
    string_ty       *dd;
    int             number_of_errors;
    string_list_ty  search_path;

    trace(("remove_file_undo_main()\n{\n"));
    arglex();
    string_list_ty wl;
    log_style_ty log_style = log_style_append_default;
    while (arglex_token != arglex_token_eoln)
    {
        switch (arglex_token)
        {
        default:
            generic_argument(remove_file_undo_usage);
            continue;

        case arglex_token_file:
        case arglex_token_directory:
            if (arglex() != arglex_token_string)
                remove_file_undo_usage();
            // fall through...

        case arglex_token_string:
            s2 = str_from_c(arglex_value.alv_string);
            wl.push_back(s2);
            str_free(s2);
            break;

        case arglex_token_baseline:
        case arglex_token_branch:
        case arglex_token_change:
        case arglex_token_delta:
        case arglex_token_delta_date:
        case arglex_token_delta_from_change:
        case arglex_token_development_directory:
        case arglex_token_grandparent:
        case arglex_token_number:
        case arglex_token_project:
        case arglex_token_trunk:
            cid.command_line_parse(remove_file_undo_usage);
            continue;

        case arglex_token_nolog:
            if (log_style == log_style_none)
                duplicate_option(remove_file_undo_usage);
            log_style = log_style_none;
            break;

        case arglex_token_wait:
        case arglex_token_wait_not:
            user_ty::lock_wait_argument(remove_file_undo_usage);
            break;

        case arglex_token_base_relative:
        case arglex_token_current_relative:
            user_ty::relative_filename_preference_argument
            (
                remove_file_undo_usage
            );
            break;

        case arglex_token_symbolic_links:
        case arglex_token_symbolic_links_not:
            user_ty::symlink_pref_argument(remove_file_undo_usage);
            break;
        }
        arglex();
    }
    cid.command_line_check(remove_file_undo_usage);
    if (!wl.size())
    {
        error_intl(0, i18n("no file names"));
        remove_file_undo_usage();
    }

    //
    // take the locks and read the change state
    //
    change_cstate_lock_prepare(cid.get_cp());
    lock_take();

    log_open(cid.get_cp()->logfile_get(), cid.get_up(), log_style);

    //
    // It is an error if the change is not in the in_development state.
    // It is an error if the change is not assigned to the current user.
    //
    if (!cid.get_cp()->is_being_developed())
        change_fatal(cid.get_cp(), 0, i18n("bad rmu state"));
    if (cid.get_cp()->is_a_branch())
        change_fatal(cid.get_cp(), 0, i18n("bad cp undo branch"));
    if (nstring(cid.get_cp()->developer_name()) != cid.get_up()->name())
        change_fatal(cid.get_cp(), 0, i18n("not developer"));

    //
    // Search path for resolving filenames.
    //
    cid.get_cp()->search_path_get(&search_path, true);

    //
    // Find the base for relative filenames.
    //
    nstring_list n_search_path(search_path);
    nstring base(search_path_base_get(n_search_path, cid.get_up()));

    //
    // resolve the path of each file
    // 1.   the absolute path of the file name is obtained
    // 2.   if the file is inside the development directory, ok
    // 3.   if the file is inside the baseline, ok
    // 4.   if neither, error
    //
    string_list_ty wl2;
    number_of_errors = 0;
    for (j = 0; j < wl.size(); ++j)
    {
        string_list_ty  wl_in;

        s1 = wl[j];
        if (s1->str_text[0] == '/')
            s2 = str_copy(s1);
        else
            s2 = os_path_join(base.get_ref(), s1);
        cid.get_up()->become_begin();
        s1 = os_pathname(s2, 1);
        cid.get_up()->become_end();
        str_free(s2);
        s2 = 0;
        for (k = 0; k < search_path.size(); ++k)
        {
            s2 = os_below_dir(search_path[k], s1);
            if (s2)
                break;
        }
        str_free(s1);
        if (!s2)
        {
            sub_context_ty  *scp;

            scp = sub_context_new();
            sub_var_set_string(scp, "File_Name", wl[j]);
            change_error(cid.get_cp(), scp, i18n("$filename unrelated"));
            sub_context_delete(scp);
            ++number_of_errors;
            continue;
        }
        change_file_directory_query(cid.get_cp(), s2, &wl_in, 0);
        if (wl_in.size())
        {
            int             used;

            //
            // If the user named a directory, add all of the
            // source files in that directory, provided they
            // are not already in the change.
            //
            used = 0;
            for (k = 0; k < wl_in.size(); ++k)
            {
                fstate_src_ty   *src_data;
                string_ty       *s3;

                s3 = wl_in[k];
                src_data =
                    cid.get_cp()->file_find(nstring(s3), view_path_first);
                assert(src_data);
                if (src_data && candidate(src_data))
                {
                    if (wl2.member(s3))
                    {
                        sub_context_ty  *scp;

                        scp = sub_context_new();
                        sub_var_set_string(scp, "File_Name", s3);
                        change_error
                        (
                            cid.get_cp(),
                            scp,
                            i18n("too many $filename")
                        );
                        sub_context_delete(scp);
                        ++number_of_errors;
                    }
                    else
                        wl2.push_back(s3);
                    ++used;
                }
            }
            if (!used)
            {
                sub_context_ty  *scp;

                scp = sub_context_new();
                if (s2->str_length)
                    sub_var_set_string(scp, "File_Name", s2);
                else
                    sub_var_set_charstar(scp, "File_Name", ".");
                sub_var_set_long(scp, "Number", (long)wl_in.size());
                sub_var_optional(scp, "Number");
                change_error
                (
                    cid.get_cp(),
                    scp,
                    i18n("directory $filename contains no relevant files")
                );
                sub_context_delete(scp);
                ++number_of_errors;
            }
        }
        else
        {
            if (wl2.member(s2))
            {
                sub_context_ty  *scp;

                scp = sub_context_new();
                sub_var_set_string(scp, "File_Name", s2);
                change_error(cid.get_cp(), scp, i18n("too many $filename"));
                sub_context_delete(scp);
                ++number_of_errors;
            }
            else
                wl2.push_back(s2);
        }
        str_free(s2);
    }
    wl = wl2;

    //
    // ensure that each file is part of the change
    //
    for (j = 0; j < wl.size(); ++j)
    {
        fstate_src_ty   *c_src_data;

        s1 = wl[j];
        c_src_data = cid.get_cp()->file_find(nstring(s1), view_path_first);
        if (!c_src_data)
        {
            c_src_data =
                cid.get_cp()->file_find_fuzzy(nstring(s1), view_path_first);
            if (c_src_data)
            {
                sub_context_ty  *scp;

                scp = sub_context_new();
                sub_var_set_string(scp, "File_Name", s1);
                sub_var_set_string(scp, "Guess", c_src_data->file_name);
                change_error
                (
                    cid.get_cp(),
                    scp,
                    i18n("no $filename, closest is $guess")
                );
                sub_context_delete(scp);
            }
            else
            {
                sub_context_ty  *scp;

                scp = sub_context_new();
                sub_var_set_string(scp, "File_Name", s1);
                change_error(cid.get_cp(), scp, i18n("no $filename"));
                sub_context_delete(scp);
            }
            ++number_of_errors;
            continue;
        }
        if (!candidate(c_src_data))
        {
            sub_context_ty  *scp;

            scp = sub_context_new();
            sub_var_set_string(scp, "File_Name", s1);
            change_error(cid.get_cp(), scp, i18n("bad rm undo $filename"));
            sub_context_delete(scp);
            ++number_of_errors;
            continue;
        }
        cid.get_cp()->file_remove(s1);
    }
    if (number_of_errors)
    {
        sub_context_ty  *scp;

        scp = sub_context_new();
        sub_var_set_long(scp, "Number", number_of_errors);
        sub_var_optional(scp, "Number");
        change_fatal(cid.get_cp(), scp, i18n("remove file undo fail"));
        // NOTREACHED
        sub_context_delete(scp);
    }

    //
    // Remove the difference files,
    // and the dummy files,
    // if they exist.
    //
    dd = cid.get_cp()->development_directory_get(0);
    cid.get_up()->become_begin();
    for (j = 0; j < wl.size(); ++j)
    {
        s1 = wl[j];
        s2 = os_path_join(dd, s1);

        //
        // This is not as robust in the face of errors
        // as using commit.  Its merit is its simplicity.
        //
        // It plays nice with the change_maintain_symlinks_to_baseline
        // call below.
        //
        // Also, the rename-and-delete shenanigans take
        // a long time over NFS, and users expect this
        // to be fast.
        //
        if (os_exists(s2))
            os_unlink(s2);
        str_free(s2);

        //
        // Always unlink the difference file.
        //
        s2 = str_format("%s/%s,D", dd->str_text, s1->str_text);
        if (os_exists(s2))
            commit_unlink_errok(s2);
        str_free(s2);

        //
        // Always unlink the merge backup file.
        //
        s2 = str_format("%s/%s,B", dd->str_text, s1->str_text);
        if (os_exists(s2))
            commit_unlink_errok(s2);
        str_free(s2);
    }
    cid.get_up()->become_end();

    //
    // the number of files changed, or the version did,
    // so stomp on the validation fields.
    //
    change_build_times_clear(cid.get_cp());

    //
    // If the file manifest of the change is altered (e.g. by aenf, aenfu,
    // aecp, aecpu, etc), or the contents of any file is changed, the
    // UUID is cleared.  This is because it is no longer the same change
    // as was received by aedist or aepatch, and the UUID is invalidated.
    //
    change_uuid_clear(cid.get_cp());

    //
    // Maintain the symlinks (etc) to the baseline.
    //
    change_maintain_symlinks_to_baseline(cid.get_cp(), cid.get_up());

    // remember we are about to
    bool recent_integration = cid.get_cp()->run_project_file_command_needed();
    if (recent_integration)
        cid.get_cp()->run_project_file_command_done();

    //
    // write the data and release the lock
    //
    cid.get_cp()->cstate_write();
    commit();
    lock_release();

    //
    // run the change file command
    // and the project file command if necessary
    //
    cid.get_cp()->run_remove_file_undo_command(&wl, cid.get_up());
    if (recent_integration)
        cid.get_cp()->run_project_file_command(cid.get_up());

    //
    // verbose success message
    //
    for (j = 0; j < wl.size(); ++j)
    {
        sub_context_ty  *scp;

        scp = sub_context_new();
        sub_var_set_string(scp, "File_Name", wl[j]);
        change_verbose
        (
            cid.get_cp(),
            scp,
            i18n("remove file undo $filename complete")
        );
        sub_context_delete(scp);
    }
    trace(("}\n"));
}


//
// NAME
//      remove_file_undo
//
// SYNOPSIS
//      void remove_file_undo(void);
//
// DESCRIPTION
//      The remove_file_undo function is used to
//      dispatch the 'aegis -ReMove_file_Undo' command to the relevant
//      function to do it's work.
//

void
remove_file_undo(void)
{
    static arglex_dispatch_ty dispatch[] =
    {
        { arglex_token_help, remove_file_undo_help, 0 },
        { arglex_token_list, remove_file_undo_list, 0 },
    };

    trace(("remove_file_undo()\n{\n"));
    arglex_dispatch(dispatch, SIZEOF(dispatch), remove_file_undo_main);
    trace(("}\n"));
}


// vim: set ts=8 sw=4 et :
