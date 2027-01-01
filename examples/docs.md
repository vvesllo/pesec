# types
pesec is interpret language without user types, it only have a few
## number
any digit like `1`, `2`, `123.45` etc
## string
text covered by quotes: `"hello"`, `"world"`
## function
function typed value: `fn() { return 69; }`, `fn (a) { return "hi, "+ "pesec"; }`


# operators
## let
defines a variable or constant: 
```
let a = 69; // mutable
let b; // mutable
b = 13.37;
let c : 420;  // constant
```
## if-else
conditional operator
```
if cond then_body else else_body;
```
it returns a value that can be assigned to variable or constant
```
let a : if true { 1; } else { 2; };
let b : if false { 1; }; // b == none
```

## while
loop operator
```
while cond body;
```
it returns a value that can be assigned to variable or constant
```
let a : while i > 0 { ... };
```
if loop ending without breaking it will go in `else` body
```
let a : while false { ... } else { ... };
```
---
> my english is terrible, so sorry about text mistakes