setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  root_dir="$(cd "$( dirname "$BATS_TEST_FILENAME" )/.." >/dev/null 2>&1 && pwd)"
  PATH="$root_dir/bin:$PATH"
  examples_dir="$root_dir/examples"
}

# Advanced Edge Cases
# ---------------------

@test "tempo show with unsorted offsets should return sorted observations" {
  run tempo show < "$examples_dir/unsorted_offsets.ts"
  assert_success
  assert_line --index 0 "2025-01-01T00:00:20 -5"
  assert_line --index 1 "2025-01-01T00:01:00 30"
  assert_line --index 2 "2025-01-01T00:01:40 10"
}

@test "tempo show with duplicate offsets should use the last value" {
  run tempo show < "$examples_dir/duplicate_offsets.ts"
  assert_success
  assert_line --index 0 "2025-10-20T10:00:10 99"
  assert_line --index 1 "2025-10-20T10:00:20 80"
}

@test "tempo show with a date in year 2038 returns an error" {
  run tempo show < "$examples_dir/year_2038.invalid"
  [ "$status" -eq 2 ]
  assert_output "error: invalid datetime (2038-01-20T00:00:00)"
}

@test "tempo show with a date in year 1901 returns an error" {
  run tempo show < "$examples_dir/year_1901.invalid"
  [ "$status" -eq 2 ]
  assert_output "error: invalid datetime (1901-12-31T23:59:59)"
}

@test "tempo describe with only a date and no observations should show size 0" {
  run tempo describe < "$examples_dir/date_only.ts"
  assert_success
  assert_output --partial "Size: 0"
}

@test "tempo show with a completely empty file returns an error" {
  run tempo show < "$examples_dir/truly_empty.invalid"
  [ "$status" -eq 2 ]
  assert_output "error: invalid datetime format (should be YYYY-mm-DDTHH:MM:SS)"
}
