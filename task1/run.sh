OUTPUT_FILE="input_test_results.txt"
> "$OUTPUT_FILE"

LENGTHS=(1000 10000 100000 500000 1000000)

CHARS='abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_+-=[]{}|:\"'"'"',<>/? '

echo "Starting tests with strings containing special characters..." | tee -a "$OUTPUT_FILE"

for LEN in "${LENGTHS[@]}"; do
    echo "=== Generating string of length $LEN with special characters ===" | tee -a "$OUTPUT_FILE"
    echo "Parameters: string_length=$LEN" >> "$OUTPUT_FILE"

    STRING=$(tr -dc "$CHARS" < /dev/urandom | head -c $LEN)

    INPUT="$STRING"$'\n'

    echo "$INPUT" | ./a.out >> "$OUTPUT_FILE" 2>&1

    echo "" >> "$OUTPUT_FILE"
    echo "Test with length $LEN completed." | tee -a /dev/tty >> "$OUTPUT_FILE"
done

echo "All tests completed. Results saved to $OUTPUT_FILE"