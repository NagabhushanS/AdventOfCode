import java.util.Scanner;
import java.math.BigInteger;
import java.io.File;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.List;
import java.util.Queue;
import java.util.Set;
import java.util.HashSet;

public class src {
    public static BigInteger apply(BigInteger val, String rawInstruction) {
        String instruction = rawInstruction.substring(1, rawInstruction.length() - 1);

        if (instruction.startsWith("*")) {
            return val.multiply(new BigInteger(instruction.substring(1)));
        } else if (instruction.startsWith("/")) {
            return val.divide(new BigInteger(instruction.substring(1)));
        } else if (instruction.contains("->")) {
            String[] parts = instruction.split("->");
            return new BigInteger(val.toString().replace(parts[0], parts[1]));
        } else if (instruction.equals("oct")) {
            return new BigInteger(val.toString(8));
        } else if (instruction.equals("bksp")) {
            return val.divide(BigInteger.TEN);
        } else {
            if (val.equals(BigInteger.ZERO)) {
                return new BigInteger(instruction);
            } else {
                return new BigInteger(val.toString() + instruction);
            }
        }
    }

    public static void part1(int depth, BigInteger current, List<String> allInstructions, Set<BigInteger> reachable) {
        reachable.add(current);
        if (depth == 3) {
            return;
        }
        for (String instruction : allInstructions) {
            part1(depth + 1, apply(current, instruction), allInstructions, reachable);
        }
    }

    public static long part2(List<String> allInstructions) {
        boolean[] mark = new boolean[10000];
        Queue<Integer> queue = new ArrayDeque<Integer>();
        mark[0] = true;
        queue.add(0);

        BigInteger maxVal = BigInteger.valueOf(9999);
        long sum = 0;

        while (!queue.isEmpty()) {
            int cur = queue.poll();
            sum += cur;
            BigInteger curBig = BigInteger.valueOf(cur);

            for (String instruction : allInstructions) {
                BigInteger nextBig = apply(curBig, instruction);
                if (nextBig.compareTo(maxVal) <= 0) {
                    int next = nextBig.intValue();
                    if (!mark[next]) {
                        mark[next] = true;
                        queue.add(next);
                    }
                }
            }
        }

        return sum;
    }

    public static void main(String[] args) throws Exception {
        Scanner in = new Scanner(new File("input.txt"));

        List<String> instructions = new ArrayList<String>();
        while (in.hasNext()) {
            instructions.add(in.next());
        }
        in.close();

        Set<BigInteger> reachable1 = new HashSet<BigInteger>();
        part1(0, BigInteger.ZERO, instructions, reachable1);

        BigInteger ans1 = BigInteger.ZERO;
        for (BigInteger val : reachable1) {
            ans1 = ans1.add(val);
        }

        long ans2 = part2(instructions);

        System.out.println("ans1: " + ans1 + ", ans2: " + ans2);
    }
}