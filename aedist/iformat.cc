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

#include <common/ac/assert.h>

#include <common/trace.h>

#include <aedist/iformat.h>


iformat::~iformat()
{
    trace(("%s\n", __PRETTY_FUNCTION__));
}


iformat::iformat(const input::pointer &a_deeper) :
    deeper(a_deeper),
    current_token(token_eof)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    assert(deeper);
}


iformat::token_t
iformat::get_next_token(void)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    current_name.clear();
    current_value.reset();
    current_token = get_token_inner(current_name, current_value);
    trace(("current_token = %s\n", token_name(current_token)));
    trace(("current_name = %s\n", current_name.quote_c().c_str()));
    trace(("current_value ~= %s\n", current_value->name().c_str()));
    assert(current_value);
    return current_token;
}


iformat::token_t
iformat::get_current_token(void)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    if (!current_value)
    {
        trace(("first time through\n"));
        return get_next_token();
    }
    trace(("return %s\n", token_name(current_token)));
    return current_token;
}


input::pointer
iformat::get_current_value(void)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    trace(("%s\n", current_value->name().quote_c().c_str()));
    return current_value;
}


nstring
iformat::get_current_name(void)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    trace(("return %s\n", current_name.quote_c().c_str()));
    return current_name;
}


void
iformat::fatal_error(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    nstring text = nstring::vformat(fmt, ap);
    va_end(ap);
    deeper->fatal_error(text.c_str());
}


const char *
iformat::token_name(token_t tok)
{
    switch (tok)
    {
    case token_eof:
        return "token_eof";

    case token_project_name:
        return "token_project_name";

    case token_change_number:
        return "token_change_number";

    case token_meta_data:
        return "token_meta_data";

    case token_patch:
        return "token_patch";

    case token_source:
        return "token_source";

    case token_partition:
        return "token_partition";

    default:
        break;
    }
    return "huh?";
}


// vim: set ts=8 sw=4 et :
