#gdb -x gdb_script.gdb ./programm
set args test_map.cub
break 21
run
s
b 66
c
s
lay n
list