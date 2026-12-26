# tour.ml - a quick tour of every feature

# math and comparisons
let x = (4 + 2) * 3 / 2;
print(x >= 9 and x != 10);
print(not false);
print(17 % 5);

# if / else if / else  (no parentheses needed)
let score = 82;
if score >= 90 {
    print("A");
} else if score >= 80 {
    print("B");
} else {
    print("keep going");
}

# while loop
let i = 0;
while i < 3 {
    print(i);
    i = i + 1;
}

# for loop over a range (0, 1, 2, 3, 4)
for n in 0..5 {
    print(n * n);
}

# functions are values
fn add(a, b) {
    return a + b;
}
let plus = add;
print(plus(2, 3));

# closures
fn makeCounter() {
    let count = 0;
    fn next() {
        count = count + 1;
        return count;
    }
    return next;
}
let counter = makeCounter();
print(counter());  # 1
print(counter());  # 2