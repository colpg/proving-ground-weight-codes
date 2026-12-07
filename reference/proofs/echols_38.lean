import WeightCodes.Statements

-- Known certificate: William Echols (2026). Original source and MIT notice in
-- reference/ECHOLS-LICENSE; binary words converted to Nat in the source's order.
theorem WeightCodes.echols_38 : WeightCodes.echols_38.Statement := by
  refine ⟨[6733349, 13466698, 19411807, 347689157, 38823614, 42153457,
           53866792, 56562307, 68792201, 77647228, 84306914, 99690547,
           107733584, 113124614, 130326733, 137584402, 143923631, 155294456,
           162498881, 168613828, 184063001, 199381094, 206179543, 215467168,
           226249228, 428631093, 252871477, 260653466, 405455531, 328764642,
           439626449, 354780822, 337516152, 318983757, 503921190, 373610771,
           492975496, 412328030], rfl, ?_⟩
  set_option maxRecDepth 100000 in
  set_option maxHeartbeats 0 in
  decide +kernel
