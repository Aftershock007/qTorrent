# qTorrent

qTorrent is a C++ project for learning how a BitTorrent client works.

Right now it can encode and decode bencoded data, calculate a SHA1 hash, and read a magnet link. It reads one line at a time from the terminal and prints a result. It does not download files yet.

## Start here

Read these pages in order if you are new to the project.

| Page | What you will learn |
| --- | --- |
| [Data flow](docs/data-flow.md) | Where input goes and which code handles it |
| [Bencoding](docs/bencoding.md) | How values become bytes and how the code reads them back |
| [SHA1 hashing](docs/sha1.md) | How the hash is built and what the metainfo tests check |
| [Magnet links](docs/magnet-uri.md) | How a magnet link is split apart and what each field means |
| [Running and testing](docs/development.md) | How to run commands, check results, and update the docs |
| [Future work](docs/roadmap.md) | What the later test folders cover |
| [Interview notes](docs/interview.md) | How to explain the project in your own words |

The docs contain Mermaid flowcharts. GitHub displays them as diagrams when you open the Markdown files. In a local editor, use a Markdown preview that supports Mermaid.

## Run the project

You need a C++ compiler with C++17 support. Run these commands from the project folder.

```bash
g++ -std=c++17 -O2 -o .prog main.cpp
./.prog
```

Enter a command and press Enter.

```text
ENCODE str hello
```

The result is:

```text
5:hello
```

You can enter more commands in the same session. On Linux or macOS, press Ctrl+D on an empty line to finish.

## Check the current features

```bash
bash run_tests.sh 01
bash run_tests.sh 02
bash run_tests.sh 03
```

The current code passes all 9 bencoding tests, all 3 metainfo tests, and all 4 magnet link tests. The metainfo tests check hashing of the supplied bytes. They do not check reading a complete torrent file. The magnet tests check parsing of the link text. They do not contact a tracker or a peer.

The repository also has tests for stages 04 through 13. Those stages are not implemented. Running `bash run_tests.sh` currently gives 16 passed and 54 failed.
