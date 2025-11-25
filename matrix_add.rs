use std::io;

// 정수 한 개 입력받는 함수
fn read_int(prompt: &str) -> i32 {
    println!("{}", prompt);
    let mut s = String::new();
    io::stdin().read_line(&mut s).unwrap();
    s.trim().parse::<i32>().expect("정수를 입력하세요")
}

fn main() {
    let rows = read_int("행 개수 입력:");
    let cols = read_int("열 개수 입력:");

    let rows = rows as usize;
    let cols = cols as usize;

    // 행렬 A, B, C 생성
    let mut a: Vec<Vec<i32>> = vec![vec![0; cols]; rows];
    let mut b: Vec<Vec<i32>> = vec![vec![0; cols]; rows];
    let mut c: Vec<Vec<i32>> = vec![vec![0; cols]; rows];

    println!("행렬 A 입력:");
    for i in 0..rows {
        for j in 0..cols {
            let msg = format!("A[{}][{}] = ", i, j);
            a[i][j] = read_int(&msg);
        }
    }

    println!("행렬 B 입력:");
    for i in 0..rows {
        for j in 0..cols {
            let msg = format!("B[{}][{}] = ", i, j);
            b[i][j] = read_int(&msg);
        }
    }

    // 행렬 덧셈
    for i in 0..rows {
        for j in 0..cols {
            c[i][j] = a[i][j] + b[i][j];
        }
    }

    println!("\n===== 결과 행렬 A + B =====");
    for i in 0..rows {
        for j in 0..cols {
            print!("{:4}", c[i][j]);
        }
        println!();
    }
}


