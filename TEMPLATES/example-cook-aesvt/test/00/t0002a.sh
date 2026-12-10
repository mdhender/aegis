#!/bin/sh
#
# test command line arguments
#
tmp=/tmp/$$
here=`pwd`
if [ $? -ne 0 ]; then exit 2; fi

bin=$here/${1-.}/bin

no_result()
{
        echo NO RESULT 1>&2
        cd $here
        rm -rf $tmp
        exit 2
}
fail()
{
        echo FAILED 1>&2
        cd $here
        rm -rf $tmp
        exit 1
}
pass()
{
        cd $here
        rm -rf $tmp
        exit 0
}
trap "no_result" 1 2 3 15

mkdir $tmp
if [ $? -ne 0 ]; then no_result; fi
cd $tmp
if [ $? -ne 0 ]; then no_result; fi

#
# with input like this
#
cat > test.in << 'foobar'
1
(24 - 22)
-(4 - 7)
2 * 2
10 / 2
4 + 2
10 - 3
foobar
if [ $? -ne 0 ]; then no_result; fi

#
# the output should look like this
#
cat > test.ok << 'foobar'
1
2
3
4
5
6
7
foobar
if [ $? -ne 0 ]; then no_result; fi

#
# run the calculator
# and see if the results match
#
# (Use /dev/null for input in case input redirect fails;
# don't want the test to hang!)
#
$bin/calc test.in test.out < /dev/null
if [ $? -ne 0 ]; then fail; fi
diff test.ok test.out
if [ $? -ne 0 ]; then fail; fi

$bin/calc test.in < /dev/null > test.out.2
if [ $? -ne 0 ]; then fail; fi
diff test.ok test.out.2
if [ $? -ne 0 ]; then fail; fi

#
# make sure complains about rubbish
# on the command line
#
$bin/calc -trash < test.in > test.out 2>&1
if [ $? -ne 1 ]; then fail; fi

#
# this much worked
#
pass
