// Dit is een testprogramma voor een Rust-achtige compiler.

fn factorial(n: i32) -> i32 {
    // Recursieve functie om de faculteit van een getal te berekenen
    if n <= 1 {
        1
    } else {
        n * factorial(n - 1)
    }
}

fn main() {
    // Variabelen declareren
    let x: i32 = 10; // Niet-mutable variabele
    let mut y: i32 = 20; // Mutable variabele
    let condition: bool = true; // Bool literal

    // Gebruik van blokken
    let z: i32 = {
        let temp: i32 = x + y;
        temp * 2
    };

    // Groeperen van expressies
    let w: i32 = (x + y) * z;

    // Operator expressies
    y += 5; // Assignment operator
    let comparison: bool = (x < y) && (z > w) || condition; // ANDAND, OROR

    // if-else
    if comparison {
        println!("{comparison}");
    } else {
        println!("{comparison}");
    }

    // while-loop
    let mut counter: i32 = 3;
    while counter > 0 {
        println!("{counter}");
        counter -= 1;
    }

    // Print faculteit van een getal
    let fact: i32 = factorial(5);
    println!("{fact}");
}
