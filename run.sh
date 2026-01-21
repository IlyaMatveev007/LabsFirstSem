OUTPUT_FILE="results.txt"
LOCK_FILE="${OUTPUT_FILE}.lock"
> "$OUTPUT_FILE"
generate_qsort_sizes() {
    local sizes=(
        1000
        2000
        3500
        5000
        7500
        10000
        15000
        25000
        50000
        100000
        250000
        500000
        1000000
        2500000
        5000000
    )
    echo "${sizes[@]}"
}
generate_other_sizes() {
    local sizes=(
        1000
        5000
        10000
        20000
        30000
        50000
        70000
        100000
        130000
        160000
        200000
        250000
        300000
        400000
        500000
    )
    echo "${sizes[@]}"
}
print_header() {
    local sort_type=$1
    printf "\n" | tee -a "$OUTPUT_FILE"
    printf "=== Sort Type a=%d ===\n" "$sort_type" | tee -a "$OUTPUT_FILE"
    printf "%-15s %-15s\n" "Size" "Time(sec)" | tee -a "$OUTPUT_FILE"
    printf "%s\n" "$(printf '%.0s-' {1..35})" | tee -a "$OUTPUT_FILE"
}
run_tests() {
    local sort_type=$1
    local sizes=$2
    
    print_header "$sort_type"
    
    for size in $sizes; do
        while [ "$(jobs -rp | wc -l)" -ge 4 ]; do
            wait -n
        done
        {
            CMD="./a.out -a $sort_type -f 1 -c $size -n 10 -o 1"
            time_result=$($CMD 2>&1)
            line=$(printf "%-15d %-15s" "$size" "$time_result")
            flock -x "$LOCK_FILE" -c "printf '%s\n' \"$line\" >> '$OUTPUT_FILE' && printf '%s\n' \"$line\""
        } &
    done
    wait
}
echo "Starting benchmark tests..." | tee -a "$OUTPUT_FILE"
echo "Each test uses 10 arrays per size" | tee -a "$OUTPUT_FILE"
qsort_sizes=$(generate_qsort_sizes)
run_tests 1 "$qsort_sizes"
other_sizes=$(generate_other_sizes)
run_tests 2 "$other_sizes"
run_tests 3 "$other_sizes"

echo "" | tee -a "$OUTPUT_FILE"
echo "All tests completed. Results saved to $OUTPUT_FILE" | tee -a "$OUTPUT_FILE" 