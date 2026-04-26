#!/bin/bash
echo "=== Testing Valid Maps ==="
./cub3D maps/simple.cub &
PID=$!
sleep 2
kill $PID 2>/dev/null

echo "=== Testing Error Handling ==="
echo "Testing invalid character:"
./cub3D maps/invalid_char.cub 2>&1 | head -1

echo "Testing no player:"
./cub3D maps/no_player.cub 2>&1 | head -1

echo "Testing open map:"
./cub3D maps/open_map.cub 2>&1 | head -1

echo "Testing wrong file extension:"
./cub3D test.txt 2>&1 | head -1

echo "Testing missing file:"
./cub3D nonexistent.cub 2>&1 | head -1
