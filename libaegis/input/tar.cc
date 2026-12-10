//
// aegis - project change supervisor
// Copyright (C) 2002-2008, 2012, 2014 Peter Miller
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

#include <common/trace.h>
#include <libaegis/tar_header.h>
#include <libaegis/input/crop.h>
#include <libaegis/input/tar.h>
#include <libaegis/input/undo_all.h>


input_tar::~input_tar()
{
    trace(("~input_tar()\n"));
}


input_tar::input_tar(const input::pointer &arg) :
    deeper(arg)
{
    trace(("input_tar()\n"));
}


input_tar::pointer
input_tar::create(const input::pointer &arg)
{
    return pointer(new input_tar(arg));
}


ssize_t
input_tar::read_inner(void *, size_t)
{
    trace(("input_tar::read_inner()\n"));
    assert(0);
    return -1;
}


off_t
input_tar::ftell_inner(void)
{
    trace(("input_tar::ftell_inner()\n"));
    assert(0);
    return 0;
}


nstring
input_tar::name(void)
{
    return deeper->name();
}


off_t
input_tar::length(void)
{
    trace(("input_tar::length()\n"));
    return deeper->length();
}


static bool
all_zero(const char *buf, size_t len)
{
    while (len-- > 0)
    {
        if (*buf++)
            return false;
    }
    return true;
}


bool
input_tar::candidate(const input::pointer &ifp)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    input::pointer deeper = input_undo_all::create(ifp);

    //
    // read the file header
    //
    char header[TBLOCK];
    if
    (
        !deeper->read_strict(header, sizeof(header))
    ||
        all_zero(header, sizeof(header))
    )
        return false;
    header_ty *hp = (header_ty *)header;

    //
    // Verify checksum.
    //
    int hchksum = header_checksum_get(hp);
    if (hchksum < 0)
        return false;
    int cs2 = header_checksum_calculate(hp);
    if (hchksum != cs2)
        return false;

    //
    // Nothing wrong, probably a tarball.
    //
    return true;
}


input::pointer
input_tar::child(nstring &archive_name, bool &executable)
{
    //
    // Wade through the garbage until we find something interesting.
    //
    trace(("input_tar::child()\n{\n"));
    nstring longname;
    for (;;)
    {
        //
        // read the file header
        //
        char header[TBLOCK];
        if
        (
            !deeper->read_strict(header, sizeof(header))
        ||
            all_zero(header, sizeof(header))
        )
        {
            trace(("return NULL\n"));
            trace(("}\n"));
            return input::pointer();
        }
        header_ty *hp = (header_ty *)header;

        //
        // Get file mode
        //
        int mode = header_mode_get(hp);
        executable = ((mode & 0111) != 0);

        //
        // Verify checksum.
        //
        int hchksum = header_checksum_get(hp);
        if (hchksum < 0)
            deeper->fatal_error("tar: corrupted checksum field");
        int cs2 = header_checksum_calculate(hp);
        if (hchksum != cs2)
        {
            header_dump(hp);
            nstring s =
                nstring::format
                (
                    "tar: checksum does not match "
                        "(calculated 0%o, file has 0%o)",
                    cs2,
                    hchksum
                );
            deeper->fatal_error(s.c_str());
        }

        //
        // The essential information we want from the header is the
        // file's name and the file's size.  All that other guff is ignored.
        //
        nstring aname;
        if (!longname.empty())
        {
            aname = longname;
            longname.clear();
        }
        else
        {
            aname = header_name_get(hp);
            if (aname.empty())
                deeper->fatal_error("tar: corrupted name field");
        }
        long hsize = header_size_get(hp);
        if (hsize < 0)
            deeper->fatal_error("tar: corrupted size field");

        //
        // Work out what to do with it.
        //
        switch (header_linkflag_get(hp))
        {
        case LF_OLDNORMAL:
        case LF_NORMAL:
            trace(("normal\n"));
            if (aname[aname.size() - 1] == '/')
            {
                //
                // Throw directories away.  Aegis only likes real files.
                //
                continue;
            }
            break;

        case LF_CONTIG:
            trace(("contig\n"));
            break;

        case LF_LINK:
        case LF_SYMLINK:
        case LF_CHR:
        case LF_BLK:
        case LF_DIR:
        case LF_FIFO:
            //
            // Throw these away.  Aegis only likes real files.
            //
            trace(("throw this one away\n"));
            continue;

        case LF_LONGNAME:
            //
            // The next real file gets this_thing as its name.
            //
            trace(("longname\n"));
            longname = read_data_as_string(hsize);
            continue;

        case LF_LONGLINK:
            //
            // The next file gets this_thing as its link name.
            // (But we toss links, so toss the data).
            //
            trace(("longlink\n"));
            deeper->skip(hsize);
            padding();
            continue;

        default:
            {
                trace(("mystery file\n"));
                nstring s =
                    nstring::format
                    (
                        "tar: file type \"%c\" unknown",
                        header_linkflag_get(hp)
                    );
                deeper->fatal_error(s.c_str());
            }
            continue;
        }

        //
        // Create a new input instance.
        // the child will read everything.
        //
        trace(("real file\n"));
        archive_name = aname;
        long asize = (hsize + TBLOCK - 1) & ~(TBLOCK - 1);
        input_crop::pointer sub;
        if (asize == hsize)
        {
            sub = input_crop::create(deeper, hsize);
        }
        else
        {
            input::pointer temp = input_crop::create(deeper, asize);
            sub = input_crop::create(temp, hsize);
        }
        sub->set_name(deeper->name() + "(" + aname + ")");
        trace(("return %p\n", sub.get()));
        trace(("}\n"));
        return sub;
    }
}


void
input_tar::padding(void)
{
    trace(("input_tar::padding()\n"));
    //
    // The cast below is safe since TBLOCK is small (512).
    //
    size_t n = (size_t)(deeper->ftell() % TBLOCK);
    if (n)
        deeper->skip(TBLOCK - n);
    trace(("}\n"));
}


nstring
input_tar::read_data_as_string(size_t size)
{
    trace(("input_tar::read_data_as_string(size = %ld)\n{\n", (long)size));
    static char *strbuf;
    static size_t maximum;

    if (size > maximum)
    {
        for (;;)
        {
            maximum = maximum * 2 + 32;
            if (maximum >= size)
                break;
        }
        delete strbuf;
        strbuf = new char [maximum];
    }
    deeper->read_strictest(strbuf, size);
    while (size > 0 && strbuf[size - 1] == 0)
        --size;
    padding();
    nstring result = nstring(strbuf, size);
    trace(("return \"%s\";\n", result.c_str()));
    trace(("}\n"));
    return result;
}


// vim: set ts=8 sw=4 et :
