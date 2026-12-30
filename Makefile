pagescope: core/*.c ; gcc -Wall -g core/*.c -o pagescope
test: pagescope ; sh tests/run_tests.sh
test-json: pagescope ; echo '{"module":"contiguous","algorithm":"BEST_FIT","holes":[100,500,200,300,600],"operations":[{"op":"alloc","pid":1,"size":212}]}' | ./pagescope --json
