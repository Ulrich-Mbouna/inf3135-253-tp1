setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  root_dir="$(cd "$( dirname "$BATS_TEST_FILENAME" )/.." >/dev/null 2>&1 && pwd)"
  PATH="$root_dir/bin:$PATH"
  examples_dir="$root_dir/examples"
}

# Edge cases for dates
# --------------------

@test "tempo show with a valid leap year date should succeed" {
  run tempo show < "$examples_dir/leap_year.ts"
  assert_success
  assert_output --partial "2024-02-29T13:00:00 15"
}

@test "tempo show with a non-leap year date (Feb 29) returns an error" {
  run tempo show < "$examples_dir/not_a_leap_year.invalid"
  [ "$status" -eq 2 ]
  assert_output "error: invalid datetime (2025-02-29T12:00:00)"
}

@test "tempo show with an invalid day for the month (April 31) returns an error" {
  run tempo show < "$examples_dir/invalid_month_day.invalid"
  [ "$status" -eq 2 ]
  assert_output "error: invalid datetime (2025-04-31T10:00:00)"
}

# Edge cases for observations
# ---------------------------

@test "tempo show with extra whitespace in observations should succeed" {
  run tempo show < "$examples_dir/extra_whitespace.ts"
  assert_success
  assert_line --index 0 "2025-01-01T00:00:10 -10"
  assert_line --index 1 "2025-01-01T00:00:20 20"
  assert_line --index 2 "2025-01-01T00:00:30 30"
}

@test "tempo show with a non-integer value returns an error" {
  run tempo show < "$examples_dir/non_integer_value.invalid"
  [ "$status" -eq 2 ]
  assert_output "error: invalid observation format (0 1.23e2)"
}

@test "tempo show with an empty line in the middle of observations returns an error" {
  run tempo show < "$examples_dir/empty_line_middle.invalid"
  [ "$status" -eq 2 ]
  assert_output "error: invalid observation format ()"
}
