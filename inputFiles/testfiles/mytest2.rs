fn after() -> i32 {
  2
}

fn afterparam() -> bool {
  let result : bool;

  if after() < 10 {
    result = true;
  } else {
    result = false;
  }

  result
}

fn main(){
  let w = 3 + 3;
  let x = 3 - 3;
  let y = 3 * 3;
  let z = 3 / 3;
  let a = x + y + 1;
  let volgorde = 5 + 3 * (2 - 2);
  let mut expression: i32;
  expression = 5;
  expression -= 6;
  let boolean = true;

  let boolean = 5 < 10;
  let andBool = true && false;
  let orBool = true || false;
  let mixedbool = true && w > x || y < z;

  if x < y {
  } else {
  }

  let isBigger = if x > y {
    true
  } else {
    false
  };

  let not = !true;

  let mut x = 0;
  while x <= 2
  {
    x += 1;
  }

  let block = 5;
  {
    let block = 10;
    println!("{block}");
  }
  println!("{block}");

  let valuefunc: bool = afterparam();
  println!("{valuefunc}");
}