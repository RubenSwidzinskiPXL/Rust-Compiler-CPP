// Test file for Rust-like parser
fn main() {
    // Variable declarations
    let a: i32 = 10; // immutable
    let mut b: i32 = 20; // mutable
    let is_valid: bool = true; // bool variable

    // Integer literals and bool literals
    let x: i32 = 5;
    let y: i32 = 3;

    // Operations: addition, subtraction, multiplication, and division
    let sum = x + y; // addition
    let diff = x - y; // subtraction
    let product = x * y; // multiplication
    let quotient = x / y; // division

    // If-else expression
    if x > y && 5 == 5 {
        let result: bool = true;
    } else {
        let result: bool = false;
    }

    // While loop
    let mut counter = 0;
    while counter < 5 {
        counter = counter + 1; // increment
    }

    let result = factorial(5);

    // Block expressions
    let result = {
        let a = 10;
        let b = 20;
        a + b // block expression returning the result of a + b
    };

    // Grouped expressions
    let grouped_result = (x + y) * (5-3);

    // Assignment expressions
    let mut z: i32 = 0;
    z = x * y; // assignment with multiplication
    z += 5; // shorthand assignment (addition)
    z -= 3; // shorthand assignment (subtraction)

    // Print statement
    println!("{z}");
    println!("Hello");

    // Expression statement
    x + y; // expression statement (no result stored)

}

// Function definition and recursive calls
fn factorial(n: i32) -> i32 {
    if n == 0 {
         1
    } else {
         n * factorial(n - 1) // recursive call
    }
}

