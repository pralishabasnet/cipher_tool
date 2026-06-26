# Multi-Stream Cipher Tool

A command-driven C++ program that encrypts and decrypts text using multiple independent, seeded keystreams. Each key drives a reproducible pseudo-random sequence, so a message encrypted with a given seed decrypts back to the original with that same seed.

## How It Works

Each key is a `KeyT` object initialized with an unsigned integer **seed**. For every alphabetic character, the key pulls the next value from a seeded pseudo-random generator (`rand_r`) and uses it as a Caesar-style shift (encryption shifts forward, decryption shifts back by the same amount). Because the generator is seeded, the sequence is deterministic and fully reversible. Non-letters pass through unchanged, and each key tracks how many characters it has processed.

The `coder` program reads a batch of commands from standard input — up to 10 keys, then lines of the form `stream:direction:message` (e.g. `1:E:Hello World!`) — processes each, and prints a final report of every key's seed and call count.

## Features

- Object-oriented design: a `KeyT` class encapsulating seed, state, and encrypt/decrypt logic
- Header/implementation separation (`KeyT.h` / `KeyT.cpp`)
- Overloaded `<<` operator for printing key state
- Up to 10 independent keystreams in one run
- Stream-based input parsing and a usage report
- A separate test driver (`keyTest.cpp`) that verifies a message round-trips

## Build & Run

```bash
make                 # builds coder and keyTest
./coder < input.txt  # run the batch processor on the sample input
./keyTest            # run the round-trip test
```

## Example

Encrypting and decrypting `Hello World!` with the same seed round-trips perfectly. The included `input.txt` also decrypts a full Lorem ipsum block and Robert Frost's poem *Fire and Ice* from ciphertext — see `output.txt` for the expected results.

```
Processing: Hello World!
Direction: E
Encrypted Message: Wtsqz Yowbl!

Processing: Mvuge Eyygm!
Direction: D
Encrypted Message: Hello World!
```

## What I Learned

- Encapsulating state and behavior in a C++ class
- Using a seeded PRNG to make encryption deterministic and reversible
- Separating interface (header) from implementation
- Parsing structured input from a stream and handling edge cases

---

*Built as a C++ class project.*
