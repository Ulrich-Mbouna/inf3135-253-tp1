setup() {
  load 'bats-support/load'
  load 'bats-assert/load'
  root_dir="$(cd "$( dirname "$BATS_TEST_FILENAME" )/.." >/dev/null 2>&1 && pwd)"
  PATH="$root_dir/bin:$PATH"
  examples_dir="$root_dir/examples"
}

# Test for 'help' subcommand
# --------------------------

@test "tempo help should succeed and show usage" {
  run tempo help
  assert_success
  assert_output --partial "Usage: tempo SUBCOMMAND"
}

# Tests for 'describe' subcommand
# -------------------------------

@test "tempo describe on a simple valid file should succeed" {
  run tempo describe < "$examples_dir/1.ts"
  assert_success
  assert_output --partial "Domain: [2023-10-05T14:30:00, 2023-10-05T14:32:00]"
  assert_output --partial "Codomain: [10, 15]"
  assert_output --partial "Size: 3"
  assert_output --partial "Duration: 120"
  assert_output --partial "Amplitude: 5"
}

@test "tempo describe should show incorrect codomain due to bug" {
  # This test confirms the current behavior where codomain is based on
  # the first and last chronological values, not the actual min/max values.
  run tempo describe < "$examples_dir/describe_codomain_test.ts"
  assert_success
  # The code incorrectly reports [100, 200] instead of the true min/max of [50, 200]
  assert_output --partial "Codomain: [100, 200]"
  assert_output --partial "Size: 3"
}

@test "tempo describe on an invalid file should fail with an error" {
  run tempo describe < "$examples_dir/not_a_leap_year.invalid"
  [ "$status" -eq 2 ]
  assert_output "error: invalid datetime (2025-02-29T12:00:00)"
}

@test "tempo describe on a file with only a date should show an empty series summary" {
  run tempo describe < "$examples_dir/date_only.ts"
  assert_success
  assert_output --partial "Domain: [2025-01-01T01:01:01, 2025-01-01T01:01:01]"
  assert_output --partial "Codomain: none"
  assert_output --partial "Size: 0"
  assert_output --partial "Duration: 0"
  assert_output --partial "Amplitude: 0"
}

@test "tempo describe on a file with a single observation should have zero duration" {
  run tempo describe < "$examples_dir/single_observation.ts"
  assert_success
  assert_output --partial "Domain: [2025-11-11T11:12:51, 2025-11-11T11:12:51]"
  assert_output --partial "Codomain: [123, 123]"
  assert_output --partial "Size: 1"
  assert_output --partial "Duration: 0"
  assert_output --partial "Amplitude: 0"
}

@test "tempo describe with duplicate offsets should reflect the reduced size and negative amplitude" {
  # This test highlights that amplitude can be negative if the last value is smaller
  # than the first, and that size is correctly calculated after merging duplicates.
  run tempo describe < "$examples_dir/duplicate_offsets.ts"
  assert_success
  assert_output --partial "Size: 2"
  assert_output --partial "Amplitude: -19"
  assert_output --partial "Codomain: [99, 80]"
}