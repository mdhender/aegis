//
// aegis - project change supervisor
// Copyright (C) 2001, 2002, 2004-2006, 2008, 2012, 2014 Peter Miller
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

#ifndef AEIMPORT_CONFIG_FILE_H
#define AEIMPORT_CONFIG_FILE_H

#include <common/ac/time.h>

#include <aeimport/format.h>

void config_file(const nstring &projet_name, const format::pointer &fmt,
    time_t when, const nstring &cfg);

#endif // AEIMPORT_CONFIG_FILE_H
// vim: set ts=8 sw=4 et :
