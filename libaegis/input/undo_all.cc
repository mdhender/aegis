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

#include <common/trace.h>

#include <libaegis/input/undo_all.h>


input_undo_all::~input_undo_all()
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    trace(("buffer.size() => %ld\n", buffer.size()));
    trace_hexdump(buffer.get_data(), buffer.size());
    deeper->unread(buffer.get_data(), buffer.size());
}


input_undo_all::input_undo_all(const input::pointer &a_deeper) :
    input(),
    deeper(a_deeper)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
}


input_undo_all::pointer
input_undo_all::create(const input::pointer &a_deeper)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    return pointer(new input_undo_all(a_deeper));
}


off_t
input_undo_all::length(void)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    return deeper->length();
}


nstring
input_undo_all::name(void)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    return deeper->name();
}


ssize_t
input_undo_all::read_inner(void *data, size_t nbytes)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    ssize_t n = deeper->read(data, nbytes);
    if (n > 0)
        buffer.push_back((char *)data, n);
    trace(("buffer.size() => %ld\n", buffer.size()));
    return n;
}


off_t
input_undo_all::ftell_inner(void)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    return deeper->ftell();
}


// vim: set ts=8 sw=4 et :
