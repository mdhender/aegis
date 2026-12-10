//
//      aegis - project change supervisor
//      Copyright (C) 1999, 2003-2008, 2012, 2014 Peter Miller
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
#include <common/ac/ctype.h>

#include <common/mem.h>
#include <common/nstring/accumulator.h>
#include <common/trace.h>
#include <libaegis/input/cpio.h>
#include <libaegis/input/crop.h>
#include <libaegis/input/undo_all.h>


input_cpio::~input_cpio()
{
    trace(("%s\n", __PRETTY_FUNCTION__));
}


input_cpio::input_cpio(const input::pointer &a_deeper) :
    deeper(a_deeper)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    assert(deeper && "deeper should never be the NULL pointer");
}


input_cpio::pointer
input_cpio::create(const input::pointer &a_deeper)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    trace(("a_deeper = %p\n", a_deeper.get()));
    return pointer(new input_cpio(a_deeper));
}


bool
input_cpio::candidate(const input::pointer &ip)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    input::pointer iup = input_undo_all::create(ip);
    for (const char *magic = "070701"; *magic; ++magic)
    {
        int c = iup->getch();
        if (c != *magic)
            return false;
    }
    return true;
}


ssize_t
input_cpio::read_inner(void *, size_t)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    assert(!"don't access directly, use input_cpio::child() instead");
    return -1;
}


off_t
input_cpio::ftell_inner(void)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    assert(!"don't access directly, use child() instead");
    return 0;
}


nstring
input_cpio::name(void)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    return deeper->name();
}


off_t
input_cpio::length(void)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    return deeper->length();
}


input::pointer
input_cpio::child(nstring &archive_name)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    //
    // Return a closed input at end-of-file
    //
    trace(("input_cpio::child(this = %p)\n{\n", this));
    if (deeper->peek() < 0)
    {
        trace(("return NULL\n"));
        trace(("}\n"));
        return input::pointer();
    }
    trace(("position = 0x%lX\n", (long)deeper->ftell()));

    //
    // read the file header
    //
    for (const char *magic = "070701"; *magic; ++magic)
    {
        int c = deeper->getch();
        trace(("c = %s\n", unctrl(c)));
        if (c != *magic)
            deeper->fatal_error("cpio: wrong magic number");
    }
    trace(("mark\n"));
    hex8();     // inode
    hex8();     // mode
    hex8();     // uid
    hex8();     // gid
    hex8();     // nlinks
    hex8();     // mtime
    long hlength = hex8(); // content length
    trace_long(hlength);
    hex8();     // dev_major
    hex8();     // dev_minor
    hex8();     // rdev_major
    hex8();     // rdev_minor
    long namlen = hex8();
    trace_long(namlen);
    hex8();     // no checksum
    archive_name = get_name(namlen);
    trace(("archive_name = %s\n", archive_name.quote_c().c_str()));
    padding();

    //
    // The trailer record tells us when to stop.
    //
    if (archive_name == "TRAILER!!!")
    {
        trace(("NULL\n"));
        trace(("}\n"));
        return input::pointer();
    }

    //
    // Figure out how much of the deeper input is to be cropped out for
    // this child.
    //
    long alength = (hlength + 3) & ~3;
    trace_long(alength);
    input_crop::pointer icp;
    if (alength == hlength)
    {
        icp = input_crop::create(deeper, hlength);
    }
    else
    {
        input::pointer temp = input_crop::create(deeper, alength);
        icp = input_crop::create(temp, hlength);
    }

    //
    // Set the name of the child, so we get nice error messages.
    //
    nstring filename = deeper->name() + "(" + archive_name + ")";
    icp->set_name(filename);

    //
    // Report success.
    //
    trace(("return %p\n", icp.get()));
    trace(("}\n"));
    return icp;
}


void
input_cpio::padding(void)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    //
    // The following cast is safe since the result of the % operation
    // will be a small number (between 0 and 3).
    //
    size_t n = (size_t)(deeper->ftell() % 4);
    if (n)
        deeper->skip(4 - n);
}


int
input_cpio::hex_digit(bool &first)
{
    int c = deeper->getch();
    switch (c)
    {
    default:
        fatal_error("cpio: invalid hex digit");
        // NOTREACHED

    case ' ':
        if (first)
            return 0;
        fatal_error("cpio: invalid hex number");
        // NOTREACHED

    case '0': case '1': case '2': case '3': case '4':
    case '5': case '6': case '7': case '8': case '9':
        first = false;
        return (c - '0');

    case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
        first = false;
        return (c - 'a' + 10);

    case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
        first = first;
        return (c - 'A' + 10);
    }
}


long
input_cpio::hex8(void)
{
    long result = 0;
    bool first = true;
    for (int j = 0; j < 8; ++j)
    {
        int c = hex_digit(first);
        result = (result << 4) + c;
    }
    if (first)
        deeper->fatal_error("cpio: invalid hex number");
    return result;
}


nstring
input_cpio::get_name(long namlen)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    trace(("input_cpio::get_name(namelen = %ld)\n", namlen));
    static nstring_accumulator name_buffer;

    //
    // make sure out name_buffer is big enough.
    //
    if (namlen < 2)
        deeper->fatal_error("cpio: invalid name length");
    --namlen;

    //
    // Read the filename, checking each character.
    //
    name_buffer.clear();
    for (long j = 0; j < namlen; ++j)
    {
        int c = deeper->getch();
        if (c <= 0)
            deeper->fatal_error("cpio: short file");
        if (isspace((unsigned char)c))
            deeper->fatal_error("cpio: invalid name (white space)");
        if (!isprint((unsigned char)c))
            deeper->fatal_error("cpio: invalid name (unprintable)");
        name_buffer.push_back(c);
    }

    //
    // Must have a NUL on the end.
    //
    if (deeper->getch() != 0)
        deeper->fatal_error("cpio: invalid character");

    //
    // Build the result and return.
    //
    trace(("name_buffer = \"%.*s\"\n", (int)name_buffer.size(),
        name_buffer.get_data()));
    return name_buffer.mkstr();
}


bool
input_cpio::is_remote(void)
    const
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    return deeper->is_remote();
}


// vim: set ts=8 sw=4 et :
