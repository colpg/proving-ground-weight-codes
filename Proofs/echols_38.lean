import WeightCodes.Statements

-- Alternate construction of the KNOWN 38-word lower bound (not a proof for 39).
-- Keep the 26 words in the 13 disjoint pairs of William Echols's 38-word
-- certificate (arXiv:2608.13906, reference/ECHOLS-LICENSE); choose 12 other
-- words by clique search. The distance distribution is 606, 24, 60, 13
-- at distances 14, 16, 18, 26, different from the published witness.
theorem WeightCodes.echols_38 : WeightCodes.echols_38.Statement := by
  refine ⟨[6733349, 13466698, 19411807, 38823614, 42153457, 53866792,
           56562307, 68792201, 77647228, 84306914, 99690547, 107733584,
           113124614, 130326733, 137584402, 143923631, 155294456, 162498881,
           168613828, 184063001, 199381094, 206179543, 215467168, 226249228,
           252871477, 260653466, 305548489, 404202062, 345035475, 386055194,
           488387681, 514144896, 328797780, 421651605, 370001959, 339415228,
           411724345, 296519338], rfl, ?_⟩
  set_option maxRecDepth 100000 in
  set_option maxHeartbeats 0 in
  decide +kernel
