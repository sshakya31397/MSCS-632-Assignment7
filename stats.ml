let mean lst =
  match lst with
  | [] -> 0.0
  | _  ->
    let sum, count = List.fold_left (fun (s,c) x -> (s +. float_of_int x, c +. 1.0)) (0.0, 0.0) lst in
    sum /. count

let median lst =
  match List.sort compare lst with
  | [] -> 0.0
  | sorted ->
    let n = List.length sorted in
    if n mod 2 = 1 then
      float_of_int (List.nth sorted (n / 2))
    else
      let a = List.nth sorted (n / 2 - 1) in
      let b = List.nth sorted (n / 2) in
      (float_of_int (a + b)) /. 2.0

let modes lst =
  let sorted = List.sort compare lst in
  let rec count_runs current count max_count acc = function
    | [] ->
      let acc = if count = max_count then current :: acc
                else if count > max_count then [current]
                else acc in
      (List.rev acc, max count max_count)
    | x :: xs when x = current -> count_runs current (count + 1) max_count acc xs
    | x :: xs ->
      let acc = if count = max_count then current :: acc
                else if count > max_count then [current]
                else acc in
      count_runs x 1 (max count max_count) acc xs
  in
  match sorted with
  | [] -> []
  | x :: xs ->
    let acc, _ = count_runs x 1 1 [] xs in
    acc

let () =
  let args = Array.to_list Sys.argv |> List.tl in
  if args = [] then (
    Printf.printf "Usage: %s <list of integers>\n" Sys.argv.(0);
  ) else (
    let ints = List.map int_of_string args in
    let m = mean ints in
    let med = median ints in
    let ms = modes ints in
    Printf.printf "Input: ";
    List.iter (fun x -> Printf.printf "%d " x) ints;
    Printf.printf "\nMean: %.3f\nMedian: %.3f\nMode(s): " m med;
    List.iter (fun x -> Printf.printf "%d " x) ms;
    Printf.printf "\n";
  )
