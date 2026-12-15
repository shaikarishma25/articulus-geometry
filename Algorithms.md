# Geometry and numerical decisions

## Shared coordinates

The 400 points occupy integer coordinates from 0 through 19 on each axis, with y increasing down the screen. The view centers the square using the smaller available dimension. Subtracting the origin and dividing by the uniform spacing maps a mouse position back to grid units. Only selection rounds a position. It accepts the nearest dot within 0.35 grid units, so clicks between dots have no effect.

## Rasterization

The drag starts at the exact pointer position. The radius is the Euclidean distance to the current pointer, updated continuously. At release, evaluate d = hypot(x - cx, y - cy) for each dot. Choose a dot if |d - r| <= 0.5. This produces a band one grid interval wide, which limits thickness while preserving the outline. It may leave small gaps on diagonals. This tolerance is a design choice.

Track the minimum and maximum d over the chosen dots. These give the tightest concentric bounds containing all selected dot centers. They can coincide on a small circle. Zero radius clears the result. An empty band has no bounds. Only the final release scans the grid.

## Circle and ellipse fitting

Subtract the selected-point mean and divide both coordinates by 10. For each normalized point solve the following relation in the least-squares sense.

    x^2 + y^2 + D x + E y + F + u(x^2 - y^2) + 2vxy = 0

For circles set u and v to zero. For ellipses the quadratic matrix Q has diagonal entries 1+u and 1-u and off-diagonal entries v. Fixing the trace to two eliminates the trivial all-zero conic. Accumulate A-transpose A and A-transpose b directly with b = -(x^2+y^2). Solve the 3 or 5 equations by Gauss-Jordan elimination with partial pivoting. Reject pivots below 1e-10.

The center is c = -inverse(Q) [D,E]^T / 2. Completing the square gives (p-c)^T Q (p-c) = k, where k = c^T Q c - F. The eigenvalues are 1 +/- hypot(u,v). Divide k by each eigenvalue and take square roots to obtain the semi-axes. The first axis angle is atan2(v,u)/2. Restore scale and translation. For a circle both axes equal sqrt(k) before rescaling.

These fits minimize algebraic residuals. Uneven sampling, outliers and short arcs can bias them. Normal equations are less robust than QR on ill-conditioned data. The ellipse solver rejects indefinite or nearly singular results (determinant below 1e-8), nonpositive k and nonfinite outputs. Some scattered selections therefore yield a warning even when a different constrained fitting method could produce an ellipse.

## Cost

For N grid points, M selected dots and p parameters, selection is O(1), rasterization and repainting are O(N) in grid operations, and fitting costs O(N + M p^2 + p^3). The mask uses O(N) space and the solver uses O(p^2) additional space. The offscreen frame uses memory proportional to the window's pixel area.
