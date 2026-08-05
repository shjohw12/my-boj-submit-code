import java.util.Scanner;
import java.math.BigInteger;

class Main {
	public static void main(String[] args) {
		Scanner scan = new Scanner(System.in);
		int TC = scan.nextInt();
		for (int tc=1; tc<=TC; tc++) {
			String s = scan.next();
			s += "000000000000000000000000000000";
			BigInteger n = new BigInteger(s);
			BigInteger le = new BigInteger("10000000000");
			BigInteger ri = new BigInteger("1000000000000000000000000000000000000000000000000000000000000");
			BigInteger res = new BigInteger("0");
			while (ri.subtract(le).signum() >= 0) {
				BigInteger mid = le.add(ri).divide(BigInteger.valueOf(2));
				if (mid.multiply(mid).multiply(mid).subtract(n).signum() <= 0) {
					le = mid.add(BigInteger.valueOf(1));
					res = mid;
				}
				else {
					ri = mid.subtract(BigInteger.valueOf(1));
				}
			}
			String t = res.toString();
			int len = t.length();
			for (int i=0; i<len; i++) {
				if (i==len-10) System.out.print('.');
				System.out.print(t.charAt(i));
			}
			System.out.println();
		}
	}	
}