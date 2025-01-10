fn add_with_return(a: i32, b: i32) -> i32 {
    return a + b; // Explicit return statement
}

fn multiply_without_return(a: i32, b: i32) -> i32 {
    a * b // Implicit return without 'return' keyword
}

fn main() {
    let x = 5;
    let y = 10;

    let sum = add_with_return(x, y);
    println!("{}", x);
    println!("{}", y);
    println!("{}", sum);

    let product = multiply_without_return(x, y);
    println!("{}", x);
    println!("{}", y);
    println!("{}", product);
}
