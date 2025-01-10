fn main() {
    let x: i32 = 5;
    let mut y: i32 = 10;

    while y > x {
        println!("{y}");
        y = y - 1;
    }

    let result: i32 = if y == x {
        x * 2
    } else {
        x + y
    };

    println!("{result}");

    println!("Done!");
}
