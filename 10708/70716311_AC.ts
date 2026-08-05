const fs = require('fs');
const filePath = process.platform == 'linux' ? '/dev/stdin' : 'input.txt';

const lines = fs.readFileSync(filePath).toString().split('\n');

const N = parseInt(lines[0]);
const M = parseInt(lines[1]);

const A = lines[2].split(' ').map((e: string) => parseInt(e) -1)

const res = new Array(N).fill(0);

for (let i = 0; i < M; i++) {
	const B = lines[3 + i].split(' ').map((e: string) => parseInt(e) -1)

	let x = 0;

	for (let j = 0; j < N; j++) {
		if (B[j] != A[i]) {
			x += 1;
		} else {
			res[j] += 1;
		}
	}

	res[A[i]] += x;
}

res.forEach(e => console.log(e));