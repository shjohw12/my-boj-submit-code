let fs = require('fs');
let lines = fs.readFileSync('/dev/stdin').toString().split('\n');
// let lines = fs.readFileSync('./input.txt').toString().split('\n');

let n = parseInt(lines[0]);

let a = lines[1].split(' ').map(x => parseInt(x)).sort((x, y) => x - y);

let b = lines[3].split(' ').map(x => parseInt(x));

let ans = '';

for (var i of b) {
    let ok = false;

    for (let le = 0, ri = n - 1; le <= ri;) {
        let mid = Math.floor((le + ri) / 2);
        // let mid = parseInt((le + ri) / 2);

        if (a[mid] == i) {
            ok = true;
            break;
        }

        if (a[mid] < i) {
            le = mid + 1;
        }
        else {
            ri = mid - 1;
        }
    }

    ans += (ok ? '1' : '0') + '\n';
}

console.log(ans);
