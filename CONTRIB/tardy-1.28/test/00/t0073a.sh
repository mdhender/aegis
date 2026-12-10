#!/bin/sh
#
# tardy - a tar post-processor
# Copyright (C) 2012 Peter Miller
#
# This program is free software; you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 3 of the License, or (at
# your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
# General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program. If not, see <http://www.gnu.org/licenses/>.
#

TEST_SUBJECT="dot.xz output"
. test_prelude

cat > test.ok << 'fubar'
test.in
fubar
if test $? -ne 0 ; then no_result; fi

date > test.in
if test $? -ne 0 ; then no_result; fi

tar czf test.tar.gz test.in
if test $? -ne 0 ; then no_result; fi

# run the command
tardy -auto-test test.tar.gz test.tar.xz
if test $? -ne 0 ; then fail; fi

tar tJf test.tar.xz > test.out
if test $? -ne 0 ; then fail; fi

# make sure we get the expected results
diff test.ok test.out || fail

#
# Only definite negatives are possible.
# The functionality exercised by this test appears to work,
# no other guarantees are made.
#
pass
# vim: set ts=8 sw=4 et :
