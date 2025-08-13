#!/bin/bash
echo "Running lexer test..."
cd /home/red/Desktop/work_stuff/cool_lang
./test_lexer > output.txt 2>&1
echo "Test completed. Output saved to output.txt"
cat output.txt
