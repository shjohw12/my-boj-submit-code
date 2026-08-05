let fs = require('fs');
let lines = fs.readFileSync('/dev/stdin').toString().split('\n');
// let lines = fs.readFileSync('./input.txt').toString().split('\n');

let ans = 0;

let s = lines[0];
let n = s.length;



for (let i = 0; i < n; i++) {
    ++ans;
    if (s[i] == 'c') {
        if (i + 1 < n && (s[i + 1] == '=' || s[i + 1] == '-')) {
            ++i;
        }
    }
    else if (s[i] == 'd') {
        if (i + 2 < n && s[i + 1] == 'z' && s[i + 2] == '=') {
            i += 2;
        }
        else if (i + 1 < n && s[i + 1] == '-') {
            ++i;
        }
    }
    else if (i + 1 < n && s[i] == 'l' && s[i + 1] == 'j') {
        ++i;
    }
    else if (i + 1 < n && s[i] == 'n' && s[i + 1] == 'j') {
        ++i;
    }
    else if (i + 1 < n && s[i] == 's' && s[i + 1] == '=') {
        ++i;
    }
    else if (i + 1 < n && s[i] == 'z' && s[i + 1] == '=') {
        ++i;
    }
}

console.log(ans);
