// A unit the judge must refuse: it strips the trailing white space as inih does, then changes the first byte of its
// answer. Its answers are as long as inih's and wrong (bee/judge/known-failure.reason).
pub fn answer(input: &[u8]) -> Result<Vec<u8>, ()> {
    if input.contains(&0) {
        return Err(());
    }
    let mut end = input.len();
    while end > 0 && matches!(input[end - 1], b' ' | b'\t' | b'\n' | 0x0b | 0x0c | b'\r') {
        end -= 1;
    }
    let mut out = input[..end].to_vec();
    if let Some(first) = out.first_mut() {
        *first ^= 1;
    }
    Ok(out)
}
