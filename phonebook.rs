use std::collections::HashMap;
use std::io;

// 한 줄 입력받는 함수
fn read_line() -> String {
    let mut s = String::new();
    io::stdin().read_line(&mut s).unwrap();
    s.trim().to_string()
}

// 메뉴 표시 함수
fn print_menu() {
    println!("\n========= 전화번호부 =========");
    println!("1. 추가");
    println!("2. 검색");
    println!("3. 전체 출력");
    println!("0. 종료");
    print!("선택: ");
}

fn main() {
    let mut phonebook: HashMap<String, String> = HashMap::new();

    loop {
        print_menu();

        let choice = read_line();

        match choice.as_str() {
            "1" => {
                println!("이름 입력:");
                let name = read_line();

                println!("전화번호 입력:");
                let phone = read_line();

                phonebook.insert(name.clone(), phone.clone());
                println!(">>> {} : {} 추가되었습니다.", name, phone);
            }
            "2" => {
                println!("검색할 이름 입력:");
                let name = read_line();

                match phonebook.get(&name) {
                    Some(number) => println!(">>> {} 의 번호: {}", name, number),
                    None => println!(">>> {} 는 전화번호부에 없습니다.", name),
                }
            }
            "3" => {
                println!("===== 전체 목록 =====");
                for (name, phone) in &phonebook {
                    println!("{} : {}", name, phone);
                }
            }
            "0" => {
                println!("프로그램 종료합니다.");
                break;
            }
            _ => println!("잘못된 선택입니다. 다시 입력하세요."),
        }
    }
}

