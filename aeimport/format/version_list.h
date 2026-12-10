//
// aegis - project change supervisor
// Copyright (C) 2001, 2002, 2004-2006, 2008, 2014 Peter Miller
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

#ifndef AEIMPORT_FORMAT_VERSION_LIST_H
#define AEIMPORT_FORMAT_VERSION_LIST_H

#include <common/ac/stddef.h>
#include <vector>

#include <aeimport/format/version.h>

class format_version_list
{
public:
    ~format_version_list();

    format_version_list();
    format_version_list(const format_version_list &rhs);
    format_version_list &operator=(const format_version_list &rhs);

    void swap(format_version_list &rhs);

    void append(format_version *fvp);
    void sort_by_date(void);

    bool valid(void) const;
    void validate(void) const;

    size_t size(void) const { return length; }
    format_version *get(size_t n) const { return item[n]; }
    format_version *operator[](size_t n) const { return get(n); }

// private:
    format_version **item;
    size_t          length;
    size_t          maximum;
};


#endif // AEIMPORT_FORMAT_VERSION_LIST_H
// vim: set ts=8 sw=4 et :
