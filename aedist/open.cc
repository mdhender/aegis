//
// aegis - project change supervisor
// Copyright (C) 1999, 2001-2006, 2008, 2009, 2012, 2014 Peter Miller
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

#include <common/error.h>
#include <common/str.h>
#include <common/trace.h>
#include <libaegis/input/bunzip2.h>
#include <libaegis/input/base64.h>
#include <libaegis/input/base85.h>
#include <libaegis/input/cpio.h>
#include <libaegis/input/file.h>
#include <libaegis/input/gunzip.h>
#include <libaegis/input/uudecode.h>
#include <libaegis/input/quoted_print.h>
#include <libaegis/rfc822.h>
#include <libaegis/sub.h>

#include <aedist/open.h>


input::pointer
aedist_zopen(const nstring &pathname, nstring &subject)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    trace(("pathname = %s\n", pathname.quote_c().c_str()));
    //
    // Open the input file and verify the format.
    //
    input::pointer ifp = input_file::open(pathname);
    rfc822 hdr;
    hdr.load(ifp, true);
    nstring s = hdr.get("mime-version");
    if (!s.empty())
    {
        // yes, mime header is present
        nstring ct = "application/aegis-change-set";
        s = hdr.get("content-type");
        trace(("s = %s\n", s.quote_c().c_str()));
        if (s != ct)
        {
            nstring msg =
                nstring::format
                (
                    "wrong content type (observed %s, expected %s)",
                    s.quote_c().c_str(),
                    ct.quote_c().c_str()
                );
            ifp->fatal_error(msg.c_str());
        }
    }

    //
    // Deal with the content encoding.
    //
    s = hdr.get("content-transfer-encoding");
    trace(("s = %s\n", s.quote_c().c_str()));
    s = s.downcase();
    if (!s.empty())
    {
        //
        // We could cope with other encodings here,
        // if we ever need to.
        //
        if (s == "7-bit" || s == "8-bit" || s == "binary")
        {
            // do nothing
        }
        else if (s == "base64")
        {
            //
            // The rest of the input is in base64 encoding.
            //
            if (input_base64::candidate(ifp))
            {
                error_raw("content-transfer-encoding: base64");
                ifp = input_base64::create(ifp);
            }
        }
        else if (s == "base85" || s == "btoa")
        {
            //
            // The rest of the input is in base85 encoding.
            //
            ifp = input_base85::create_if_candidate(ifp);
        }
        else if (s == "uuencode" || s == "uudecode")
        {
            //
            // The rest of the input is uuencoded.
            //
            ifp = input_uudecode::create_if_candidate(ifp);
        }
        else if (s == "quoted-printable")
        {
            //
            // The rest of the input is uuencoded.
            //
            ifp = input_quoted_printable::create_if_candidate(ifp);
        }
        else
        {
            sub_context_ty sc;
            sc.var_set_string("Name", s.quote_c());
            string_ty *tmp =
                sc.subst_intl(i18n("content transfer encoding $name unknown"));
            ifp->fatal_error(tmp->str_text);
            str_free(tmp);
        }
    }
    else
    {
        if (input_base64::candidate(ifp))
        {
            error_raw("content-transfer-encoding: base64");
            ifp = input_base64::create(ifp);
        }
        ifp = input_base85::create_if_candidate(ifp);
        ifp = input_uudecode::create_if_candidate(ifp);
        ifp = input_quoted_printable::create_if_candidate(ifp);
    }

    //
    // The contents we are interested in are
    // a gzipped cpio archive.
    //
    ifp = input_gunzip::create_if_candidate(ifp);
    ifp = input_bunzip2::create_if_candidate(ifp);

    //
    // Set the subject if they are interested.
    //
    {
        s = hdr.get("subject");
        if (s.empty())
            s =  "No Subject";
        subject = s;
        trace(("subject = %s\n", subject.quote_c().c_str()));
    }

    trace(("return %p\n", ifp.get()));
    return ifp;
}


input_cpio::pointer
aedist_open(const nstring &pathname, nstring &subject)
{
    trace(("%s\n", __PRETTY_FUNCTION__));
    input::pointer ifp = aedist_zopen(pathname, subject);
    input_cpio::pointer cpio_p = input_cpio::create(ifp);

    //
    // clean up and go home
    //
    return cpio_p;
}


// vim: set ts=8 sw=4 et :
