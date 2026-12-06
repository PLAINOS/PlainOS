//! Read-only Linux diagnostics. No shell execution, network, or privilege escalation.
use std::fs;

pub fn os_name(text: &str) -> String {
    text.lines().find_map(|line| line.strip_prefix("PRETTY_NAME="))
        .unwrap_or("Linux").trim_matches('"').to_string()
}
pub fn mem_total_kib(text: &str) -> Option<u64> {
    text.lines().find_map(|line| line.strip_prefix("MemTotal:"))?
        .split_whitespace().next()?.parse().ok()
}
pub fn json_quote(s: &str) -> String {
    let mut out = String::from("\"");
    for c in s.chars() {
        match c {
            '"' => out.push_str("\\\""), '\\' => out.push_str("\\\\"),
            '\n' => out.push_str("\\n"), '\r' => out.push_str("\\r"),
            '\t' => out.push_str("\\t"),
            c if c < '\u{20}' => out.push_str(&format!("\\u{:04x}", c as u32)),
            c => out.push(c),
        }
    }
    out.push('"'); out
}
pub fn report() -> std::io::Result<String> {
    let os = os_name(&fs::read_to_string("/etc/os-release")?);
    let kernel = fs::read_to_string("/proc/sys/kernel/osrelease")?;
    let memory = mem_total_kib(&fs::read_to_string("/proc/meminfo")?)
        .map_or("null".to_string(), |v|v.to_string());
    Ok(format!("{{\"os\":{},\"kernel\":{},\"memory_kib\":{},\"arch\":{}}}",
        json_quote(&os),json_quote(kernel.trim()), memory, json_quote(std::env::consts::ARCH)))
}
#[cfg(test)]
mod tests {
    use super::*;
    #[test] fn parses_os() { assert_eq!(os_name("NAME=X\nPRETTY_NAME=\"PlainOS\"\n"), "PlainOS"); }
    #[test] fn unknown_os() { assert_eq!(os_name("NAME=X"), "Linux"); }
    #[test] fn parses_mem() { assert_eq!(mem_total_kib("MemTotal: 2048 kB\n"),Some(2048)); }
    #[test] fn malformed_mem() { assert_eq!(mem_total_kib("MemTotal: no"),None); }
    #[test] fn missing_mem() { assert_eq!(mem_total_kib("MemFree: 3 kB"),None); }
    #[test] fn json_escaping() { assert_eq!(json_quote("\"\\\n\t\u{01}"), "\"\\\"\\\\\\n\\t\\u0001\""); }
}
