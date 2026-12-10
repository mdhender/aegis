//
// aegis - project change supervisor
// Copyright (C) 2014 Peter Miller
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

#include <common/ac/stdio.h>
#include <common/ac/stdlib.h>

#include <common/abbreviate.h>
#include <common/arglex.h>
#include <common/env.h>
#include <common/language.h>
#include <common/progname.h>
#include <common/version_stmp.h>
#include <libaegis/help.h>
#include <libaegis/os.h>

enum
{
    arglex_token_basename,
    arglex_token_dirname,
    arglex_token_dos83,
    arglex_token_keep_dot,
    arglex_token_maxlen,
    arglex_token_verbose,
};


static arglex_table_ty argtab[] =
{
    { "-Keep_Dot", arglex_token_keep_dot },
    { "-Base_Name", arglex_token_basename },
    { "-Directory_Name", arglex_token_dirname },
    { "-Maximum_Length", arglex_token_maxlen },
    { "-Base_Name_8dos3", arglex_token_dos83 },
    { "-Verbose", arglex_token_verbose },
    ARGLEX_END_MARKER
};


static void
usage(void)
{
    const char *prog = progname_get();
    fprintf(stderr, "Usage: %s <string>...\n", prog);
    exit(EXIT_FAILURE);
}


static int maxlen = 14;
static bool keep_dot = false;


static nstring
simplest(const nstring &text)
{
    return abbreviate(text, maxlen, keep_dot);
}


static nstring
abbrev_basename(const nstring &text)
{
    return abbreviate_filename(text, maxlen);
}


static nstring
abbrev_dirname(const nstring &text)
{
    return abbreviate_dirname(text, maxlen);
}


static nstring
abbrev_8dot3(const nstring &text)
{
    return abbreviate_8dos3(text);
}


typedef nstring (*func_t)(const nstring &text);

static func_t func = simplest;



int
main(int argc, char **argv)
{
    os_become_init_mortal();
    arglex_init(argc, argv, argtab);
    env_initialize();
    language_init();
    if (arglex() == arglex_token_version)
    {
        printf("version %s\n", version_stamp());
        return EXIT_SUCCESS;
    }

    bool verbose = false;
    for (;;)
    {
        switch (arglex_token)
        {
        default:
            generic_argument(usage);
            continue;

        case arglex_token_maxlen:
            if (arglex() != arglex_token_number)
                option_needs_number(arglex_token_maxlen, usage);
            maxlen = arglex_value.alv_number;
            break;

        case arglex_token_keep_dot:
            keep_dot = !keep_dot;
            break;

        case arglex_token_verbose:
            verbose = !verbose;
            break;

        case arglex_token_string:
            {
                nstring text(arglex_value.alv_string);
                nstring result = func(text);
                if (verbose)
                {
                    printf
                    (
                        "%s (%zu) => %s (%zu)\n",
                        text.quote_c().c_str(),
                        text.size(),
                        result.quote_c().c_str(),
                        result.size()
                    );
                }
                else
                {
                    printf("%s\n", result.c_str());
                }
            }
            break;

        case arglex_token_basename:
            func = abbrev_basename;
            break;

        case arglex_token_dos83:
            func = abbrev_8dot3;
            break;

        case arglex_token_dirname:
            func = abbrev_dirname;
            break;

        case arglex_token_eoln:
            return EXIT_SUCCESS;
        }
        arglex();
    }
    // NOTREACHED
}


// vim: set ts=8 sw=4 et :
