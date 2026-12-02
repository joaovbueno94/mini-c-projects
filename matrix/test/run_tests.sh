#!/usr/bin/env bash

print_red() {
	printf "\e[31m%s\e[0m\n" "$1"
}

print_green() {
	printf "\e[32m%s\e[0m\n" "$1"
}

for test in "$@"; do
	printf "%-20s" "$(basename "$test")"

	if output=$($test 2>&1); then
		print_green "-> PASS"
	else
		print_red "-> FAIL"
		echo "$output"
		exit 0
	fi
done

echo ""
print_green "ALL PASSED"
