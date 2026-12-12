pagescope: core/*.c ; gcc -Wall -g core/*.c -o pagescope
test: pagescope ; echo 2 | ./pagescope
