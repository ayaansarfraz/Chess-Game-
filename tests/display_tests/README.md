# Display Tests

This folder contains test cases for the display functionality of the chess game. Each test corresponds to a case from 3.1 to 3.5 in the test list.

## Test Files Description

Each test consists of an input (.in) file and an expected output (.out) file:

- **test_text_display.in/out** — Test 3.1: Text display synchronization
- **test_graphic_display.in/out** — Test 3.2: Graphic display synchronization
- **test_check_message.in/out** — Test 3.3: Check state message
- **test_checkmate_message.in/out** — Test 3.4: Checkmate message
- **test_stalemate_message.in/out** — Test 3.5: Stalemate message

## How to Use

### Manual Testing

You can run each test manually by redirecting the input file to your chess program. For example:

```bash
cd tests/display_tests
../../chess < test_check_message.in
```

### Expected Output

Each `.out` file contains the expected output for the corresponding test. You can use these to verify that your implementation behaves correctly:

```bash
../../chess < test_check_message.in > result.txt
diff result.txt test_check_message.out
```

No output from the diff command indicates that your implementation matches the expected behavior. 