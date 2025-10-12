tests = test_tempo test_input test_describe test_show test_memory \
test_edge_cases test_advanced_edge_cases test_subcommands

.PHONY: test

test: $(tests)

$(tests):
	bats-core/bin/bats $@.bats
