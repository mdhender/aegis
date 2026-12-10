//
//      aegis - project change supervisor
//      Copyright (C) 2004-2006, 2008, 2012, 2014 Peter Miller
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

#include <libaegis/input/crop.h>
#include <common/trace.h>


input_crop::~input_crop()
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    if (pos < maximum)
    {
        trace(("deeper->skip(%ld)\n", maximum - pos));
        deeper->skip(maximum - pos);
    }
}


input_crop::input_crop(const input::pointer &a_deeper, size_t a_maximum) :
    deeper(a_deeper),
    maximum(a_maximum),
    pos(0)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    trace(("maximum = %ld\n", (long)maximum));
}


input_crop::pointer
input_crop::create(const input::pointer &a_deeper, size_t a_maximum)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    return pointer(new input_crop(a_deeper, a_maximum));
}


ssize_t
input_crop::read_inner(void *data, size_t len)
{
    trace(("%s\n{\n", __PRETTY_FUNCTION__));

    if (pos >= maximum)
        return 0;
    if (pos + len > maximum)
    {
        //
        // The cast below is safe since (maximum - pos) < len < SIZE_MAX.
        //
        len = (size_t)(maximum - pos);
    }

    ssize_t nbytes = deeper->read(data, len);
    if (nbytes > 0)
        pos += nbytes;
    trace(("return %zd\n", nbytes));
    trace(("}\n"));
    return nbytes;
}


off_t
input_crop::ftell_inner(void)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    trace(("return %ld\n", (long)pos));
    return pos;
}


nstring
input_crop::name(void)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    if (name_cache.empty())
        name_cache = deeper->name();
    trace(("  return %s\n", name_cache.quote_c().c_str()));
    return name_cache;
}


off_t
input_crop::length(void)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    trace(("return %ld\n", (long)maximum));
    return maximum;
}


void
input_crop::keepalive(void)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    deeper->keepalive();
}


bool
input_crop::is_remote(void)
    const
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    return deeper->is_remote();
}


// vim: set ts=8 sw=4 et :
