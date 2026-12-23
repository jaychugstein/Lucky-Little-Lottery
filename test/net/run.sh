#!/bin/sh
# the pool half of main/net.c, copied out as it is, against two pretend pools
cd "$(dirname "$0")" && rm -f /tmp/mockpool.ctl
sed -n '/-- pool$/,$p' ../../main/net.c > pool_part.inc
gcc -O1 -w -o net_test net_test.c ../../main/mine.c ../../main/cJSON.c -lm -lpthread || exit 1
python3 mock_pool.py & P=$!
sleep 1; ./net_test; R=$?
kill $P; rm -f net_test pool_part.inc; exit $R
