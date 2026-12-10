//
//      aegis - project change supervisor
//      Copyright (C) 1999, 2001-2006, 2008, 2012, 2014 Peter Miller
//
//      This program is free software; you can redistribute it and/or modify
//      it under the terms of the GNU General Public License as published by
//      the Free Software Foundation; either version 3 of the License, or
//      (at your option) any later version.
//
//      This program is distributed in the hope that it will be useful,
//      but WITHOUT ANY WARRANTY; without even the implied warranty of
//      MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//      GNU General Public License for more details.
//
//      You should have received a copy of the GNU General Public License
//      along with this program. If not, see
//      <http://www.gnu.org/licenses/>.
//

#include <common/ac/assert.h>

#include <common/str.h>
#include <common/str_list.h>
#include <common/trace.h>
#include <libaegis/ael/column_width.h>
#include <libaegis/col.h>
#include <libaegis/cstate.fmtgen.h>
#include <libaegis/help.h>
#include <libaegis/input/cpio.h>
#include <libaegis/meta_parse.h>
#include <libaegis/os.h>
#include <libaegis/output/bit_bucket.h>
#include <libaegis/sub.h>

#include <aedist/arglex3.h>
#include <aedist/iformat.h>
#include <aedist/list.h>
#include <aedist/open.h>
#include <aedist/usage.h>


void
list_main(void)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    cstate_ty       *change_set;
    size_t          j;
    string_ty       *ofn = 0;
    output::pointer head_col;
    output::pointer body_col;
    int             left;
    output::pointer usage_col;
    output::pointer action_col;
    output::pointer file_name_col;
    arglex();
    nstring ifn;
    nstring iformat_name;
    while (arglex_token != arglex_token_eoln)
    {
        switch (arglex_token)
        {
        default:
            generic_argument(usage);
            continue;

        case arglex_token_file:
            if (!ifn.empty())
                duplicate_option(usage);
            switch (arglex())
            {
            default:
                option_needs_file(arglex_token_file, usage);
                // NOTREACHED

            case arglex_token_string:
                ifn = arglex_value.alv_string;
                break;

            case arglex_token_stdio:
                ifn = "-";
                break;
            }
            break;

        case arglex_token_output:
            if (ofn)
                duplicate_option(usage);
            switch (arglex())
            {
            default:
                option_needs_file(arglex_token_file, usage);

            case arglex_token_string:
                ofn = str_from_c(arglex_value.alv_string);
                break;

            case arglex_token_stdio:
                ofn = str_from_c("");
                break;
            }
            break;

        case arglex_token_input_format:
            if (!iformat_name.empty())
                duplicate_option(usage);
            if (arglex() != arglex_token_string)
            {
                option_needs_string(arglex_token_input_format, usage);
                // NOTREACHED
            }
            iformat_name = arglex_value.alv_string;
            trace(("iformat_name = %s\n", iformat_name.quote_c().c_str()));
            {
                nstring lc_name = iformat_name.downcase();
                if (lc_name == "help" || lc_name == "list")
                {
                    iformat::list();
                    exit(EXIT_SUCCESS);
                }
            }
            break;
        }
        arglex();
    }

    //
    // Open the input file and verify the format.
    //
    trace(("open file\n"));
    os_become_orig();
    nstring s;
    input::pointer ip = aedist_zopen(ifn, s);
    assert(ip);
    assert(!s.empty());

    iformat::pointer ifmt_p = iformat::factory(iformat_name, ip);
    ifmt_p->get_next_token();
    trace(("token => %s\n", iformat::token_name(ifmt_p->get_current_token())));
    os_become_undo();

    //
    // Set the listing title from the change set subject line.
    //
    trace(("open output\n"));
    col::pointer colp = col::open(ofn);
    head_col = colp->create(0, 0, (const char *)0);
    body_col = colp->create(INDENT_WIDTH, 0, (const char *)0);
    colp->title("Distribution Change Set", s.c_str());

    //
    // read the project name from the archive,
    // and use it to default the project if not given
    //
    trace(("extract project name\n"));
    os_become_orig();
    head_col->fputs("PROJECT");
    colp->eoln();
    if (ifmt_p->get_current_token() == iformat::token_project_name)
    {
        trace(("pocess project name\n"));
        input::pointer ifp = ifmt_p->get_current_value();
        assert(ifp);

        nstring pname;
        if (!ifp->one_line(pname) || pname.empty())
            ifmt_p->fatal_error("short file");
        trace(("pname = %s\n", pname.quote_c().c_str()));
        ifp.reset();

        body_col->fputs(pname);

        ifmt_p->get_next_token();
    }
    else
    {
        trace(("no project name in archive\n"));
        ifmt_p->fatal_error("expected etc/project-name");
        body_col->fputs("Unknown project");
    }
    os_become_undo();

    //
    // read the change number from the archive, and use it to default
    // the change number if not given, and if possible.
    //
    os_become_orig();
    body_col->fputs(", change ");
    if (ifmt_p->get_current_token() == iformat::token_change_number)
    {
        trace(("process change number\n"));
        input::pointer ifp = ifmt_p->get_current_value();
        assert(ifp);

        nstring chnum;
        if (!ifp->one_line(chnum) || chnum.empty())
            ifmt_p->fatal_error("short file");
        ifp.reset();

        body_col->fputs(chnum);

        ifmt_p->get_next_token();
    }
    else
    {
        trace(("no change number in archive\n"));
        body_col->fputs("unknown");
    }
    colp->eoln();
    os_become_undo();

    //
    // get the change details from the input
    //
    os_become_orig();
    if (ifmt_p->get_current_token() == iformat::token_meta_data)
    {
        trace(("process meta-data\n"));
        input::pointer ifp = ifmt_p->get_current_value();
        assert(ifp);
        change_set = (cstate_ty *)parse_input(ifp, &cstate_type);
        ifp.reset();

        ifmt_p->get_next_token();
    }
    else
    {
        trace(("no meta-data in archive\n"));
        ifmt_p->fatal_error("expected etc/change-set");
    }
    os_become_undo();

    //
    // finish consuming input
    //
    // This sets us up well if we extend .ae files to have multiple
    // change sets, or maybe using MIME multi-part.
    //
    os_become_orig();
    while (ifmt_p->get_current_token() != iformat::token_eof)
    {
#if 0
        if (ifmt_p->get_current_token() != iformat::token_partition)
        {
            // move on to next change set
            ifmt_p->get_next_token();
            os_become_undo();
            colp->eject();
            goto an_other_change_set;
        }
#endif
        input::pointer ifp = ifmt_p->get_current_value();
        output_bit_bucket::create() << ifp;
        ifp.reset();

        ifmt_p->get_next_token();
    }
    os_become_undo();

    //
    // Make sure we like the change set at a macro level.
    //
    if
    (
        !change_set->brief_description
    ||
        !change_set->description
    ||
        !change_set->src
    ||
        !change_set->src->length
    )
        ifmt_p->fatal_error("bad change set");
    for (j = 0; j < change_set->src->length; ++j)
    {
        cstate_src_ty   *src_data;

        src_data = change_set->src->list[j];
        if
        (
            !src_data->file_name
        ||
            !src_data->file_name->str_length
        ||
            !(src_data->mask & cstate_src_action_mask)
        ||
            !(src_data->mask & cstate_src_usage_mask)
        )
            ifmt_p->fatal_error("bad file info");
    }

    colp->need(3);
    head_col->fputs("SUMMARY");
    colp->eoln();
    body_col->fputs(change_set->brief_description);
    colp->eoln();

    colp->need(5);
    head_col->fputs("DESCRIPTION");
    colp->eoln();
    body_col->fputs(change_set->description);
    colp->eoln();

    //
    // cause
    //
    colp->need(5);
    head_col->fputs("CAUSE");
    colp->eoln();
    body_col->fprintf
    (
        "This change was caused by %s.",
        change_cause_ename(change_set->cause)
    );
    colp->eoln();

    //
    // files
    //
    colp->need(5);
    head_col->fputs("FILES");
    colp->eoln();

    left = INDENT_WIDTH;
    usage_col = colp->create(left, left + USAGE_WIDTH, "Type\n-------");
    left += USAGE_WIDTH + 1;

    action_col =
        colp->create(left, left + ACTION_WIDTH, "Action\n--------");
    left += ACTION_WIDTH + 1;

    file_name_col = colp->create(left, 0, "File Name\n-----------");

    for (j = 0; j < change_set->src->length; ++j)
    {
        cstate_src_ty *src_data = change_set->src->list[j];
        assert(src_data->file_name);
        usage_col->fputs(file_usage_ename(src_data->usage));
        action_col->fputs(file_action_ename(src_data->action));
        file_name_col->fputs(src_data->file_name);
        if (src_data->move)
        {
            switch (src_data->action)
            {
            case file_action_create:
                file_name_col->fputs("\nMoved from ");
                file_name_col->fputs(src_data->move);
                break;

            case file_action_remove:
                file_name_col->fputs("\nMoved to ");
                file_name_col->fputs(src_data->move);
                break;

            case file_action_modify:
            case file_action_insulate:
            case file_action_transparent:
                assert(0);
                break;
            }
        }
        colp->eoln();
    }

    cstate_type.free(change_set);
}


// vim: set ts=8 sw=4 et :
