fn foo() -> i32
{
  5
}

fn bar() -> i32
{
  let x = true;
  6
}

fn main()
{
  let mut x = 5;
  x -= 5;
  let mut y = 6;
  let mut z = x + y;
  z = 5;
  let a = (x + y) * (5 - 3);
  let int: i32 = 5;
  let test: bool;
  test = true;
  println!("{test}");
  y = 5;
  let iftest = if x < y {
    let x = 5;
    y = 10;
    let oopsie = 5;
    5
  } else {6 + 2};
  let i: bool = (x <y) && (iftest>z) || true;
  let x: i32;
  x = foo();
  let function = bar();
}

fn after(){}