import java.io.*

fun main() {
//    val file = File(System.getProperty("user.dir") + "/src/main/kotlin", "input.txt")
//    with(BufferedReader(FileReader(file))) {
    with(BufferedReader(InputStreamReader(System.`in`))) {
        with(BufferedWriter(OutputStreamWriter(System.out))) {
            val (_, M) = readLine().split(" ").map { it.toInt() };
            write(readLines().map { if (2 * it.count { it == 'O' } > M) 1 else 0 }.reduce { acc, i -> acc + i }.toString())
            flush()
            close()
        }
        close()
    }
}