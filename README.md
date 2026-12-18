# Fix a missed thermometer reading

A firmware reviewer looks after a fictional room thermometer. Firmware is the program that runs on the small controller inside a device. Sometimes the sensor finishes a reading too late. After that, the thermometer stops showing new readings even when later readings arrive on time. You will reproduce this fault, write a test that catches it, make a small fix in `firmware.c` and hand your evidence to the reviewer. Only the reviewer decides whether to test and release the fix on a real device.

You do not need a physical board or any earlier hardware knowledge. A simulator is a program that copies part of how a device behaves. The simulator here runs on your own computer. It models only event timing, request IDs and display updates.

## 1. Get the files

On the repository page at https://github.com/welica-app/room-thermometer-firmware-fix choose **Code**, then **Download ZIP**. You do not need an account. Extract the ZIP into a folder you can write to, such as Documents. Open folders until you see `firmware.c`, `simulator.c` and the `cases` folder together. This is the starter folder.

## 2. Open a terminal in the starter folder

A terminal is a window where you type commands. Type each command on its own line and press Enter.

- **Windows:** Open the starter folder in File Explorer. Click the address bar, type `powershell` and press Enter.
- **macOS:** Open Terminal. Type `cd ` with a space after it. Drag the starter folder into the window and press Enter.
- **Linux:** In your file manager, choose **Open in Terminal** for the starter folder.

## 3. Install the two tools

You need two free tools. Neither needs an account, a key or a payment card.

- **Zig 0.17.1** is a compiler, which is a tool that turns C code into a program you can run. Download the prebuilt release that matches your system and processor from [the Zig releases page](https://ziglang.org/download/). There are builds for Windows (x86-64 and ARM64), macOS (Intel and ARM64) and Linux. Extract it to a folder **outside** the starter folder, so Git only records project files. Then add that Zig folder to PATH for your terminal session. PATH is the list of folders the terminal searches for commands. In Windows PowerShell, run `$env:Path = "C:\path\to\zig;$env:Path"`. On macOS or Linux, run `export PATH="/path/to/zig:$PATH"`. In each command, replace the example path with the path of your Zig folder.
- **Git** is a version control tool. It records which files changed. Install it from [the Git downloads page](https://git-scm.com/downloads).

Check both tools. `zig version` should print `0.17.1`. `git --version` should print a version number.

## 4. Save the starting point with Git

If the starter has no Git repository yet, run `git init`. If Git asks who you are, set an identity for this project only:

```text
git config user.name "Project learner"
git config user.email "learner@example.invalid"
```

Then save the supplied files:

```text
git add .
git commit -m "Save supplied starter"
```

## 5. Build and run the first check

| System | Build | First run |
| --- | --- | --- |
| macOS or Linux | `zig cc -std=c99 -Wall -Wextra firmware.c simulator.c -o thermometer` | `./thermometer cases/normal.csv` |
| Windows PowerShell | `zig cc -std=c99 -Wall -Wextra firmware.c simulator.c -o thermometer.exe` | `.\thermometer.exe cases/normal.csv` |

The simulator prints one line for each check. The line shows the case, the time, the expected result, the observed result and PASS or FAIL. For the normal case, the check should expect a fresh reading of raw 213, which means 21.3 °C, and it should PASS. Save this output.

Next, run the same program with `cases/late.csv` in place of `cases/normal.csv`. One check in this case fails on the supplied code. That failure is the fault you will fix. Save both late-case results.

After each run, note the exit status. The simulator returns 0 when every check passes, 1 when any check fails and 2 when the case file is not valid.

## 6. Read before you change anything

`device_reference.md` gives the timing rule, the output rules and the exact CSV format. `board_diagram.svg` shows where the sensor signal enters the controller. `supplied_board_capture.csv` is fictional board evidence. Keep it separate from your own simulator output in every record you make. Write your expected results in `handover-template.md` before you ask an AI assistant for anything.

## 7. Using an AI assistant

Use ChatGPT Free in text chat. Where it is offered, you may be able to use it signed out, or you may need a free sign-in. You must be at least 13 and meet any higher local minimum age. Anyone under 18 needs permission from a parent or legal guardian. Check [the supported regions](https://help.openai.com/en/articles/7947663-chatgpt-and-openai-api-supported-countries-and-territories) and do not try to get around any restriction. Paste only excerpts of the supplied `firmware.c`, `firmware.h` and `device_reference.md` and the CSV fields. Review every suggestion yourself and record it in `ai-record-template.md`.

**If you cannot use ChatGPT.** You can run an offline AI assistant on your own computer instead. It needs no account. It uses llama.cpp, a free program that runs an AI model on your computer. The model is a file that writes the replies.

1. On [the llama.cpp b13435 releases page](https://github.com/ggml-org/llama.cpp/releases/tag/b13435), download the archive that matches your system and processor. The Windows CPU archives are for arm64 and x64. The Ubuntu archives are for arm64 and x64. The macOS archive is for Apple Silicon (arm64) only. If no archive matches your computer, use the documented online route instead. These steps were run only on Apple Silicon macOS. Extract the whole archive. Keep the library files that come with it next to the program.
2. Download [qwen2.5-coder-0.5b-instruct-q4_k_m.gguf](https://huggingface.co/Qwen/Qwen2.5-Coder-0.5B-Instruct-GGUF/blob/main/qwen2.5-coder-0.5b-instruct-q4_k_m.gguf). It is 491,400,064 bytes, about 491 MB. Save it in the same folder as the program.
3. In that folder, make a text file called `prompt.txt`. Put in your own expected results and only the relevant excerpts of `firmware.c` and `device_reference.md`.
4. Open a terminal in that folder and run the command for your system.

macOS or Linux:

```text
./llama-completion -m qwen2.5-coder-0.5b-instruct-q4_k_m.gguf --offline --device none --fit off -c 2048 --single-turn --simple-io --no-display-prompt -n 300 --temp 0.2 -f prompt.txt
```

Windows PowerShell:

```text
.\llama-completion.exe -m qwen2.5-coder-0.5b-instruct-q4_k_m.gguf --offline --device none --fit off -c 2048 --single-turn --simple-io --no-display-prompt -n 300 --temp 0.2 -f prompt.txt
```

## 8. At the end

Of the source code files, edit only `firmware.c`. You also complete the supplied file `learner-regression.csv`, which has only a header row. Rebuild, then run `learner-regression.csv` and the five files in `cases`. Run `learner-regression.csv` on the supplied code first as well, so you can see it fail before your fix. Then save your work:

```text
git add firmware.c learner-regression.csv
git commit -m "Fix thermometer recovery"
git rev-parse --short HEAD
```

The last command prints your build ID. A build ID is the ID of your local commit. It does not prove that the firmware was released on a device.

## About this data

All the case files and the board capture were made for this project. They contain no readings from real equipment.
