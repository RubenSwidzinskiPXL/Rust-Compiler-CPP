fn foo(x : &mut i32) {
    *x = 20;
}
fn main() {
    let mut x = 5;
    foo(&mut x);
    println!("{x}");
}