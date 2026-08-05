import java.io.BufferedReader;
import java.io.BufferedWriter;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.OutputStreamWriter;
import java.util.StringTokenizer;

public class Main {
    public static void main(String[] args) throws IOException {
        BufferedReader read = new BufferedReader(new InputStreamReader(System.in));
        BufferedWriter write = new BufferedWriter(new OutputStreamWriter(System.out));
        StringTokenizer token;

        int y = Integer.parseInt(read.readLine());

        y += 1998 - 2541;

        write.write(String.valueOf(y) + "\n");

        write.flush();
        write.close();
        read.close();
    }
}