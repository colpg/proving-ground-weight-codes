namespace WeightCodes

/-- Count ones in exactly the lowest `width` binary places, including leading zeros. -/
def ones : Nat → Nat → Nat
  | 0, _ => 0
  | n+1, x => (x % 2) + ones n (x / 2)

/-- Words are ordinary natural-number masks. The range check prevents ignored high bits. -/
def valid : List Nat → Bool
  | [] => true
  | x :: xs =>
    (decide (x < 2^29) && (ones 29 x == 13)) &&
    (xs.all fun y => decide (14 ≤ ones 29 (x ^^^ y))) && valid xs

/-- Exactly m words suffice: any larger feasible code contains an m-word subcode.
    At distance fourteen duplicate entries cannot pass. No linearity or symmetry is required. -/
def HasCode (m : Nat) : Prop := ∃ xs : List Nat, xs.length = m ∧ valid xs = true

end WeightCodes
