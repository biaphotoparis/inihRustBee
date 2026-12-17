# The units of the port

The reference is inih (`reference/ini.c`, unchanged, BSD 3-clause: `reference/LICENSE.txt`). A unit is one file,
`port/src/<unit>.rs`, with one public function:

```rust
pub fn answer(input: &[u8]) -> Result<Vec<u8>, ()>
```

It answers exactly as the reference does on every input the judge draws: the same bytes, or `Err(())` where the
reference refuses. Nothing else is measured. Every unit refuses an input that holds a zero byte (inih reads C
strings), except where said below.

What a unit may hold: `std` and what it allocates (`String`, `Vec`…), safe Rust only, rustc 1.75, edition 2021,
no other crate. It may not hold these words: `static unsafe extern macro_rules include include_str include_bytes env
option_env concat_idents asm global_asm mod fs io net process thread ffi os path libc OnceLock OnceCell LazyLock
thread_local lazy_static abort exit`, nor an attribute (`#[`, `#!`) except `#[derive(...)]` or `#[inline]` alone on a
line. Nothing is kept from one call to the next: each answer depends on its input alone.

## `rstrip`, `lskip`
The input is a text. `rstrip` answers the text without its trailing white space (inih's `ini_rstrip`), `lskip` the
text without its leading white space (`ini_lskip`). White space is C's `isspace` in the C locale: space, `\t`, `\n`,
`\v`, `\f`, `\r`; no other byte.

## `find_chars_or_comment`
The first byte of the input names a set of characters (0: none, 1: `]`, 2: `=:`), any other first byte is refused,
and the rest is the text. The answer is `ini_find_chars_or_comment`'s result, as the offset in the text of the
first byte of the set, or of an inline comment (a `;` after a white space byte), or the text's length when there is
none: four bytes, little-endian.

## `parse`
The first byte of the input names one of nine settings of inih (the ones its own tests are built with), the rest is
the text of an INI file:

| byte | setting of inih |
| --- | --- |
| 0 | the defaults |
| 1 | `INI_MAX_LINE=20` |
| 2 | `INI_ALLOW_MULTILINE=0` |
| 3 | `INI_ALLOW_INLINE_COMMENTS=0` |
| 4 | `INI_STOP_ON_FIRST_ERROR=1` |
| 5 | `INI_STOP_ON_FIRST_ERROR=1` and `INI_MAX_LINE=20` |
| 6 | `INI_HANDLER_LINENO=1` |
| 7 | `INI_CALL_HANDLER_ON_NEW_SECTION=1` |
| 8 | `INI_ALLOW_NO_VALUE=1` |

Any other first byte is refused. The answer is what inih's own test program (`tests/unittest.c`) prints for the
file with that setting: its handler's log, then `e=` and what `ini_parse_string_length` returns, then a line end.
The log is, for each call of the handler: when the name is absent or the section is not the one of the last line
printed, the line `... [<section>]`; then, when there is a name, `... <name>[=<value>];` (with `;  line <n>` and
two blanks before `line` in the setting 6); and the handler refuses (returns 0) when the name is `user` and the
value `parse_error`. The reference is `harness/c/variant.c`: read it for the exact text.

The nine settings are the nine of inih's tests that change what a file means. The ones that only change how C
manages memory (`INI_USE_STACK=0`, `INI_ALLOW_REALLOC`, `INI_INITIAL_ALLOC`, `INI_CUSTOM_ALLOCATOR`) and the one
that reads a file that does not exist (`ini_parse`'s `-1`) mean nothing in Rust: they are not units.
