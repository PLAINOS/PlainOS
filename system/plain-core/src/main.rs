fn main() {
    match plain_core::report() {
        Ok(report) => println!("{report}"),
        Err(e) => { eprintln!("plain-system: {e}"); std::process::exit(1); }
    }
}
