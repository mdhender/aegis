/*
 * fhist - file history and comparison tools
 * Copyright (C) 1994, 1995, 1998, 2002, 2008, 2010, 2012 Peter Miller
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or (at
 * your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include <common/patchlevel.h>
#include <common/version_stmp.h>


const char *
version_stamp(void)
{
    return PATCHLEVEL;
}


const char *
copyright_years(void)
{
    return COPYRIGHT_YEARS;
}


/* vim: set ts=8 sw=4 et : */
