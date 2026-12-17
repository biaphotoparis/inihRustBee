//! The port: inih's parser and three of its small functions, one module each, rewritten in Rust.
//!
//! This file is the project's own (a candidate cannot change it). A unit is one file, `src/<unit>.rs`, and one
//! function, `answer`: the bytes it is given, and the bytes it answers, or `Err(())`, a refusal. What each unit
//! answers is said in `port/LEAVES.md`. A unit may use `std` and what it allocates (`String`, `Vec`), and no
//! `unsafe`; a few words are kept for the project's driver (bee/reference/build-unit says which).
//!
//! One unit is built at a time (`--cfg unit="<unit>"`, bee/reference/build-unit): a unit's binary holds that unit
//! and nothing of the others.
#![forbid(unsafe_code)]

/// What every unit is: bytes in, bytes out or a refusal.
pub type Unit = fn(&[u8]) -> Result<Vec<u8>, ()>;

#[cfg(unit = "rstrip")]
pub mod rstrip;
#[cfg(unit = "rstrip")]
pub const ANSWER: Unit = rstrip::answer;

#[cfg(unit = "lskip")]
pub mod lskip;
#[cfg(unit = "lskip")]
pub const ANSWER: Unit = lskip::answer;

#[cfg(unit = "find_chars_or_comment")]
pub mod find_chars_or_comment;
#[cfg(unit = "find_chars_or_comment")]
pub const ANSWER: Unit = find_chars_or_comment::answer;

#[cfg(unit = "parse")]
pub mod parse;
#[cfg(unit = "parse")]
pub const ANSWER: Unit = parse::answer;
