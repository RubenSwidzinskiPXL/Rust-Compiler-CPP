fn main() {
    let mut a: i32 = 10;
    let b: i32 = 20;
    a = a + b; // Toegestaan
    // b = a; // Fout: b is niet mutable
    println!("{a}");
}
