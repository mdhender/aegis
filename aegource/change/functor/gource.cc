//
// aegis - project change supervisor
// Copyright (C) 2013, 2014 Peter Miller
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

#include <common/ac/ctype.h>
#include <common/ac/stdio.h>
#include <common/ac/string.h>

#include <libaegis/change/file.h>

#include <aegource/change/functor/gource.h>


change_functor_gource::~change_functor_gource()
{
}


change_functor_gource::change_functor_gource() :
    change_functor(false, false)
{
}


static change_cause_ty
change_cause_get(change::pointer cp)
{
    cstate_ty *cs = cp->cstate_get();
    return cs->cause;
}


static nstring
extract_email_user_name(const nstring &text)
{
    const char *cp = text.c_str();
    for (;;)
    {
        const char *at = strchr(cp, '@');
        if (!at)
            return nstring();
        const char *start = at;
        while (start > cp && isalnum((unsigned char)start[-1]))
            --start;
        if (start < at)
            return nstring(start, at - start);
        cp = at + 1;
    }
}


void
change_functor_gource::operator()(const change::pointer &cp)
{
    //
    // From the gource wiki:
    //
    // If you want to use Gource to visualize something other than the
    // supported log formats, there is a pipe ('|') delimited custom log
    // format option:
    // timestamp - A unix timestamp of when the update occured.
    // username - The name of the user who made the update.
    // type - initial for the update type - (A)dded, (M)odified or (D)eleted.
    // file - Path of the file updated.
    // colour - A colour for the file in hex (FFFFFF) format. Optional.
    //
    time_t ts = cp->completion_timestamp();
    nstring timestamp = nstring::format("%ld", (long)ts);

    nstring username(cp->developer_name());
    nstring email = extract_email_user_name(cp->description_get());
    if (!email.empty())
        username = email;

    // use the same colours as aeget/get/project/change_cause.cc
    const char *colour = "404040";
    switch (change_cause_get(cp))
    {
    case change_cause_chain:
        colour = "FF0000";
        break;

    case change_cause_internal_bug:
        colour = "FFFF00";
        break;

    case change_cause_internal_enhancement:
        colour = "00FF00";
        break;

    case change_cause_internal_improvement:
        colour = "00FFFF";
        break;

    case change_cause_external_bug:
        colour = "C0C000";
        break;

    case change_cause_external_enhancement:
        colour = "00C000";
        break;

    case change_cause_external_improvement:
        colour = "00C0C0";
        break;
    }

    //
    // now mention each file
    //
    for (size_t j = 0; ; ++j)
    {
        fstate_src_ty *src = change_file_nth(cp, j, view_path_first);
        if (!src)
            break;

        const char *type = "M";
        switch (src->action)
        {
        case file_action_create:
            type = "A";
            break;

        case file_action_modify:
        case file_action_transparent:
        case file_action_insulate:
            type = "M";
            break;

        case file_action_remove:
            type = "D";
            break;
        }

        printf
        (
            "%s|%s|%s|%s|%s\n",
            timestamp.c_str(),
            username.c_str(),
            type,
            src->file_name->str_text,
            colour
        );
    }
}


// vim: set ts=8 sw=4 et :
