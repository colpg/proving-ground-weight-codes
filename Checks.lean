import WeightCodes

-- 8191 is bits 0..12; 1040447 has bits 0..5 and 13..19.
example : WeightCodes.valid [8191, 1040447] = true := by decide
-- 516223 has bits 0..6 and 13..18 (distance 12 from 8191).
example : WeightCodes.valid [8191, 516223] = false := by decide
example : WeightCodes.valid [8191, 8191] = false := by decide
example : WeightCodes.valid [2^29 + 8191] = false := by decide
example : WeightCodes.valid [4095] = false := by decide
example : WeightCodes.valid [0] = false := by decide
