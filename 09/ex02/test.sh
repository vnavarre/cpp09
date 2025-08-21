#!/bin/bash

EXEC=./a.out
NB_PASSED=0
NB_FAILED=0

test_case() {
    input="$1"
    expected="$2"

    output=$($EXEC $input 2>/dev/null | grep "Sorted:" | cut -d':' -f2- | xargs)
    if [[ "$output" == "$expected" ]]; then
        echo "✅ [OK] Input: $input"
        ((NB_PASSED++))
    else
        echo "❌ [FAIL] Input: $input"
        echo "   Expected: $expected"
        echo "   Got     : $output"
        ((NB_FAILED++))
    fi
}

test_error() {
    input="$1"
    $EXEC $input 1>/dev/null 2>/dev/null
    if [[ $? -ne 0 ]]; then
        echo "✅ [OK] Invalid input correctly rejected: $input"
        ((NB_PASSED++))
    else
        echo "❌ [FAIL] Invalid input NOT rejected: $input"
        ((NB_FAILED++))
    fi
}

### 📦 TESTS VALIDES ###
test_case "3 5 9 7 4"         "3 4 5 7 9"
test_case "1 2 3 4 5"         "1 2 3 4 5"
test_case "5 4 3 2 1"         "1 2 3 4 5"
test_case "10 1 9 2 8 3 7 4"  "1 2 3 4 7 8 9 10"
test_case "10 5 5 3"          "3 5 5 10"
test_case "42"               "42"
test_case ""                 ""  # aucun argument, ne plante pas

### 🧨 TESTS ERREURS ###
test_error "a b c"
test_error "3 -5 6"
test_error "9999999999999999999999"

### 🧪 TEST RANDOM ###
gen_random_input() {
    COUNT=$1
    python3 -c "import random; print(' '.join(str(random.randint(0, 10000)) for _ in range($COUNT)))"
}

echo "📊 Random test (100 elements)"
random_input=$(gen_random_input 100)
sorted_expected=$(echo "$random_input" | tr ' ' '\n' | sort -n | xargs)
output=$($EXEC $random_input 2>/dev/null | grep "Sorted:" | cut -d':' -f2- | xargs)

echo "random input == $random_input"
if [[ "$output" == "$sorted_expected" ]]; then
    echo "✅ [OK] Random sort"
    ((NB_PASSED++))
else
    echo "❌ [FAIL] Random sort"
    echo "   Expected: $sorted_expected"
    echo "   Got     : $output"
    ((NB_FAILED++))
fi

### 🧾 Résumé ###
echo
echo "✅ Passed: $NB_PASSED"
echo "❌ Failed: $NB_FAILED"

exit $NB_FAILED
