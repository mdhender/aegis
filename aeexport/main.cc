//
// aegis - project change supervisor
// Copyright (C) 2014 Walter Franzini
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
// You should have received a copy of the GNU General Public License along
// with this program. If not, see <http://www.gnu.org/licenses/>.
//

#include <common/ac/stdlib.h>
#include <common/ac/stdio.h>

#include <common/env.h>
#include <common/language.h>
#include <common/nstring.h>
#include <common/progname.h>
#include <common/quit.h>
#include <common/rsrc_limits.h>



#include <libaegis/change/identifier.h>
#include <libaegis/help.h>
#include <libaegis/os.h>
#include <libaegis/project.h>
#include <libaegis/project/invento_walk.h>
#include <libaegis/version.h>

#include <aeexport/arglex3.h>
#include <aeexport/change/functor/export.h>

static void
export_usage(void)
{
    const char *progname = progname_get();

    fprintf(stderr, "usage: %s [ <option> ...]\n", progname);
    fprintf(stderr, "       %s -Help\n", progname);
    quit(1);
}

static void
export_help(void)
{
    help((char*)0, export_usage);
}


int
main(int argc, char **argv)
{
    resource_limits_init();
    os_become_init_mortal();

    arglex3_init(argc, argv);
    env_initialize();
    language_init();

    switch (arglex())
    {
    case arglex_token_help:
        export_help();
        quit(0);

    case arglex_token_version:
        version();
        quit(0);
    }


    nstring output_filename;
    project_identifier_subset_plain project;
    nstring ref;
    while (arglex_token != arglex_token_eoln)
    {
        switch (arglex_token)
        {
        default:
            generic_argument(export_usage);
            continue;

        case arglex_token_project:
            project.command_line_parse(export_usage);
            continue;

        case arglex_token_ref:
            switch (arglex())
            {
              case arglex_token_string:
                ref = nstring(arglex_value.alv_string);
                break;

            default:
                option_needs_string(arglex_token_ref, export_usage);
                // notreached
            }
            break;

        case arglex_token_output:
            if (!output_filename.empty())
                duplicate_option(export_usage);
            switch (arglex())
            {
            default:
                option_needs_files(arglex_token_output, export_usage);
                // NOTREACHED

            case arglex_token_stdio:
                output_filename = nstring("");
                break;

            case arglex_token_string:
                output_filename = nstring(arglex_value.alv_string);
                break;
            }
            break;
        }
        arglex();
    }

    if (output_filename.empty())
    {
        output_filename = nstring("");
    }

    if (ref.empty())
    {
        ref = "refs/head/master";
    }

    os_become_orig();
    output::pointer ofp = output_file::text_open(output_filename);
    os_become_undo();

    change_functor_export change_export(false, ofp, ref);
    project_inventory_walk(project.get_pp(), change_export);

    ofp << "done\n";
    ofp->flush();
    quit(0);
    return 0;
}


// vim: set ts=8 sw=4 et :
