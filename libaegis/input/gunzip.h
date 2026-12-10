//
//      aegis - project change supervisor
//      Copyright (C) 1999, 2002, 2005, 2006, 2008, 2012, 2014 Peter Miller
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

#ifndef LIBAEGIS_INPUT_GUNZIP_H
#define LIBAEGIS_INPUT_GUNZIP_H

#include <common/ac/zlib.h>

#include <libaegis/input.h>

/**
  * The input_gunzip class is used to represent an input stream which is
  * uncompressed on the fly.
  */
class input_gunzip:
    public input
{
public:
    /**
      * The destructor.
      */
    virtual ~input_gunzip();

    /**
      * The create vlass method is used to create new dynamically
      * allocated instances of this class.
      *
      * @param deeper
      *     The deeper input which this filter reads from.
      */
    static pointer create(const input::pointer &deeper);

    static bool candidate(const input::pointer &deeper);

    static pointer create_if_candidate(const input::pointer &deeper);

private:
    /**
      * The constructor.
      * It is private on purpose, use the #create class method instead.
      *
      * @param deeper
      *     The deeper input which this filter reads from.
      */
    input_gunzip(const input::pointer &deeper);

    // See base class for documentation.
    nstring name();

    // See base class for documentation.
    off_t length();

    // See base class for documentation.
    void keepalive();

    // See base class for documentation.
    ssize_t read_inner(void *data, size_t nbytes);

    // See base class for documentation.
    off_t ftell_inner();

    // See base class for documentation.
    bool is_remote() const;

    /**
      * The candidate class method is used to check the magi number of a
      * gzipped file.  All of the bytes read are unread before this method
      * returns.
      */
    static bool candidate(input &deeper);

private:
    /**
      * The deeper instance variable is used to remember the deeper
      * input which this filter reads from.
      */
    input::pointer deeper;

    z_stream stream;
    bool z_eof;
    uLong crc;
    off_t pos;
    Byte *buf;
    nstring filename;

    void zlib_fatal_error(int err);
    long getLong();
    void read_header();

    /**
      * The default constructor.
      */
    input_gunzip();

    /**
      * The copy constructor.
      */
    input_gunzip(const input_gunzip &arg);

    /**
      * The assignment operator.
      */
    input_gunzip &operator=(const input_gunzip &arg);
};

#endif // LIBAEGIS_INPUT_GUNZIP_H
// vim: set ts=8 sw=4 et :
