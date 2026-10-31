#!/usr/bin/bash


echo "Logger of executions of itself
                    is ready to serve!"
echo ""

if [ $# -ne 1 ] && [ $# -ne 2 ]; then
    echo "Icnorrect usage of script" >&2
    exit 1
fi

ORDER_FLAG=0
filename=""

while true; do 
    case "$1" in
        --descending)
            ;&
        -d)
            echo "Order is set to Descending" >&2
            ORDER_FLAG=0
            shift
            ;;
        --ascending)
            ;&
        -a)
            echo "Order is set to Ascending" >&2
            ORDER_FLAG=1
            shift
            ;;
        *.txt)
            echo "Filename recieved" >&2
            filename=$1
            shift
            ;;
        *)
            break
            ;;
    esac
done

if [ -z "$filename" ]; then
    echo "ERROR: unexpected option, file for input not set" >&2
    exit 1
fi

OUTFILE="./tests/sorted_array.txt"
tmp=""
array_size=0

if read -r -a line || [[ -n "${line[@]}" ]]; then
    echo "Recieved: ${line[@]}">&2
    array_size=${#line[@]}
fi < "$filename"

for  (( bottom_i=array_size-1; bottom_i>0; bottom_i-- )); do
    echo "Bottom-border is $bottom_i">&2
    for (( i=0; i<bottom_i; i++ )); do
        echo "current elem to compare is $i">&2
        if [ $ORDER_FLAG -eq 1 ] && [ ${line[i]} -gt ${line[i+1]} ]; then #ascending
            tmp=${line[i]}
            line[i]=${line[i+1]}
            line[i+1]=$tmp
            echo "Sub-result: ${line[@]}">&2
        elif [ $ORDER_FLAG -eq 0 ] && [ ${line[i]} -lt ${line[i+1]} ]; then #descending
            tmp=${line[i]}
            line[i]=${line[i+1]}
            line[i+1]=$tmp
            echo "Sub-result: ${line[@]}">&2
        fi
    done
done

if [ ! -w "$OUTFILE" ] && [ -f "$OUTFILE"]; then
    echo "Cannot write to file, result will be shown in stdout" >&2
    echo "${line[@]}"
else 
    echo "${line[@]}" | tee "$OUTFILE"
fi