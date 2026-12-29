#!/bin/sh
# compares real output of the core with known answers
fail=0
check() { # name, request, expected text
  if echo "$2" | ./pagescope --json | grep -qF "$3"; then echo "ok   $1"; else echo "FAIL $1"; fail=1; fi
}
REF='"reference":[1,2,3,4,1,2,5,1,2,3,4,5]}'
check "FIFO 3 frames" "{\"module\":\"replacement\",\"algorithm\":\"FIFO\",\"frames\":3,$REF" '"faults": 9'
check "FIFO 4 frames" "{\"module\":\"replacement\",\"algorithm\":\"FIFO\",\"frames\":4,$REF" '"faults": 10'
check "Next Fit after free" '{"module":"contiguous","algorithm":"NEXT_FIT","holes":[1000],"operations":[{"op":"alloc","pid":1,"size":100},{"op":"alloc","pid":2,"size":100},{"op":"free","pid":1},{"op":"alloc","pid":3,"size":50}]}' '"pid": 3, "size": 50, "success": true, "start": 200'
check "holes stay separate" '{"module":"contiguous","algorithm":"FIRST_FIT","holes":[100,500],"operations":[{"op":"alloc","pid":1,"size":212},{"op":"free","pid":1}]}' '"hole_count": 2, "largest_hole": 500'
check "paging" '{"module":"paging","page_size":256,"page_table":[5,2],"tlb_size":2,"addresses":[300]}' '"physical": 556'
exit $fail
