import java.util.Scanner;
import java.io.File;
import java.util.ArrayList;

public class src {

    public static boolean check(int count, String s) {
        char[] pattern = new char[count];
        for(int i=0; i<s.length(); i++){
            if (s.charAt(i)=='?') {
                continue;
            } else {
                if (pattern[i%count]=='\0') {
                    pattern[i%count] = s.charAt(i);
                } else if (pattern[i%count]!=s.charAt(i)) {
                    return false;
                }
            }
        }
        return true;
    }

    public static int part1(ArrayList<String> grid) {
        int ans = 0;
        for(String line : grid){
            int n = line.length();
            for(int count=1; count<=n; count++) {
                if (check(count, line)) {
                    ans += count;
                    break;
                }
                
            }
        }

        return ans;
    }

    public static int part2(ArrayList<String> grid) {
        String s = "";
        for(String line : grid){
            s += line;
        }

        return part1(new ArrayList<String>(java.util.Arrays.asList(s)));
    }

    public static void main(String[] args) throws Exception {
        Scanner in = new Scanner(new File("input.txt"));

        ArrayList<String> grid = new ArrayList<String>();

        while(in.hasNextLine()){
            String line = in.nextLine();
            grid.add(line);
        }

        System.out.println("ans1: " + part1(grid) + ", ans2: " + part2(grid));
    }
}