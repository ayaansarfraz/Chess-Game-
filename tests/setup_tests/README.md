# Setup Mode Tests

This folder contains test cases for the setup mode functionality of the chess game. Each test corresponds to a case from 2.1 to 2.5 in the test list.

## Test Files Description

Each test consists of an input (.in) file and an expected output (.out) file:

- **test_place_piece.in/out** — Test 2.1: Placing a piece on the board
- **test_remove_piece.in/out** — Test 2.2: Removing a piece from the board
- **test_set_turn.in/out** — Test 2.3: Setting the next player to move
- **test_valid_board.in/out** — Test 2.4: Valid board configuration check
- **test_invalid_board.in/out** — Test 2.5: Invalid board configuration check

## How to Use

### Manual Testing

You can run each test manually by redirecting the input file to your chess program. For example:

```bash
cd tests/setup_tests
../../chess < test_place_piece.in
```

### Expected Output

Each `.out` file contains the expected output for the corresponding test. You can use these to verify that your implementation behaves correctly:

```bash
../../chess < test_place_piece.in > result.txt
diff result.txt test_place_piece.out
```

No output from the diff command indicates that your implementation matches the expected behavior. 