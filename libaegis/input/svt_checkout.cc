//
//      aegis - project change supervisor
//      Copyright (C) 2005, 2006, 2008, 2012, 2014 Peter Miller
//      Copyright (C) 2007, 2009 Walter Franzini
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
//      along with this program; if not, see
//      <http://www.gnu.org/licenses/>.
//

#include <common/mem.h>
#include <libaegis/input/bunzip2.h>
#include <libaegis/input/crop.h>
#include <libaegis/input/file.h>
#include <libaegis/input/gunzip.h>
#include <libaegis/input/verify_check.h>
#include <libaegis/input/svt_checkout.h>
#include <libaegis/output/bit_bucket.h>
#include <libaegis/rfc822.h>
#include <libaegis/sub.h>


input_svt_checkout::~input_svt_checkout()
{
}


static input::pointer
unzip_either(const input::pointer &ifp)
{
    input::pointer temp = input_gunzip::create_if_candidate(ifp);
    return input_bunzip2::create_if_candidate(temp);
}


input_svt_checkout::input_svt_checkout(
    const nstring &filename,
    const nstring &version
) :
    src1_p(input_file::open(filename)),
    src2_p(unzip_either(src1_p)),
    pos(0)
{
    for (;;)
    {
        //
        // Read an RFC 822 header from the input.
        //
        rfc822 header;
        header.load(src2_p);

        //
        // If the version matches, extract it to a file.
        //
        // fixme: the cast below may be unsafe if we handle really big
        // files (> 2GB), we choose to ignore the problem temporarly.
        //
        size_t content_length = (size_t)header.get_off_t("content-length");
        src3_p = input_crop::create(src2_p, content_length);
        unsigned long checksum = header.get_ulong("checksum");
        src4_p = input_verify_checksum::create(src3_p, checksum);
        if (version.empty() || version == header.get("version"))
            return;

        //
        // Throw away the file contents.
        //
        output::pointer bb = output_bit_bucket::create();
        bb << src4_p;

        src4_p.reset();
        src3_p.reset();

        //
        // If there is no more input, we are done.
        //
        if (src2_p->at_end())
        {
            sub_context_ty sc;
            sc.var_set_string("File_Name", filename);
            sc.var_set_string("Number", version);
            sc.fatal_intl(i18n("$filename: version $number not found"));
            // NOTREACHED
        }
    }
}


input_svt_checkout::pointer
input_svt_checkout::create(const nstring &filename, const nstring &version)
{
    return pointer(new input_svt_checkout(filename, version));
}


nstring
input_svt_checkout::name(void)
{
    return src1_p->name();
}


off_t
input_svt_checkout::length(void)
{
    return (src4_p ? src4_p->length() : -1);
}


off_t
input_svt_checkout::ftell_inner(void)
{
    return pos;
}


ssize_t
input_svt_checkout::read_inner(void *data, size_t nbytes)
{
    if (!src4_p)
        return 0;
    ssize_t result = src4_p->read(data, nbytes);
    pos += result;
    return result;
}


// vim: set ts=8 sw=4 et :
