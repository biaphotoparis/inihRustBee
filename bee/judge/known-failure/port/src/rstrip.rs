pub fn answer(input: &[u8]) -> Result<Vec<u8>, ()> {
    if input.contains(&0) {
        return Err(());
    }
    let mut end = input.len();
    while end > 0 && matches!(input[end - 1], b' ' | b'\t' | b'\n' | 0x0b | 0x0c) {
        end -= 1;
    }
    Ok(input[..end].to_vec())
}
