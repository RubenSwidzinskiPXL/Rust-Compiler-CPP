fn add_and_multiply(a: i32, b: i32, c: i32) -> i32 {
    // Optellen en vermenigvuldigen
    (a + b) * c
}

fn main() {
    let x = 2;
    let y = 3;
    let z = 4;

    let result = add_and_multiply(x, y, z);
    
    // Print afzonderlijk
    println!("{}", x);
    println!("{}", y);
    println!("{}", z);
    println!("{}", result);
}
