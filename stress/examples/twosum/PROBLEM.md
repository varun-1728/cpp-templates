# Demo problem: Two Sum (multiple valid answers)

**Input**
```
n target
a[1] a[2] ... a[n]
```

**Output**
Two distinct 1-based indices `i j` with `a[i] + a[j] == target`.
If no such pair exists, print `-1`.

Many inputs have several valid pairs, so a plain diff against the brute force
would wrongly reject a correct answer. This is exactly when you need a checker.
