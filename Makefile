pagescope: core/*.c ; gcc -Wall -g core/*.c -o pagescope
test: pagescope ; printf '2\n3\n' | ./pagescope
