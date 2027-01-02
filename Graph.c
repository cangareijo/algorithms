#include <assert.h>
#include <complex.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void free_bool_matrix(unsigned rows, bool **matrix);
void sort_unsigned_descending(unsigned n, unsigned arr[n]);
void free_unsigned_matrix(unsigned rows, unsigned **matrix);
void swap_unsigned(unsigned *a, unsigned *b);

bool next_subset(unsigned n, bool s[n]);
bool next_partition(unsigned n, unsigned k, unsigned partition[n]);
bool next_permutation(unsigned n, unsigned p[n]);
bool is_valid_permutation(unsigned n, const unsigned p[n]);
bool equal_unsigned_arrays(unsigned n, const unsigned a[n], const unsigned b[n]);
bool uf_union(unsigned parent[], unsigned i, unsigned j);

bool **allocate_false_matrix(unsigned m, unsigned n);

unsigned count_subset_elements(unsigned n, const bool set[n]);
unsigned calculate_hadamard_denominator_bound(unsigned n);
unsigned unsignedMinimum(unsigned a, unsigned b);
unsigned unsignedMaximum(unsigned a, unsigned b);
unsigned get_max_array_value(unsigned n, const unsigned arr[n]);
unsigned count_matched_edges(unsigned n, const unsigned matching[n]);
unsigned count_used_colors(unsigned n, const unsigned coloring[n]);
unsigned uf_find(unsigned parent[], unsigned i);

unsigned **allocate_unsigned_zero_matrix(unsigned m, unsigned n);

void sort_doubles_ascending(unsigned n, double arr[n]);
void jacobi_eigenvalues(unsigned n, double A[n][n], double eigenvalues[n]);
void qr_real_eigenvalues(unsigned n, const double A[n][n], double evals[n]);
void compute_symmetric_eigenvalues(unsigned n, double matrix[n][n], double eigenvalues[n]);
void multiply_matrices(unsigned n, const double A[n][n], const double B[n][n], double C[n][n]);
void qr_eigenvalues(unsigned n, const double complex A[n][n], double complex evals[n]);
void free_matrix(unsigned m, double **matrix);
bool solve_linear_system(unsigned n, const double A[n][n], const double b[n], double x[n]);
bool invert_matrix(unsigned n, const double A[n][n], double inv[n][n]);
double calculate_euclidean_norm(unsigned n, const double a[n]);
double compute_matrix_trace(unsigned n, const double A[n][n]);
double calculate_determinant(unsigned n, const double A[n][n]);
double **allocate_zero_matrix(unsigned m, unsigned n);

typedef struct Edge {
  unsigned destination;
  double weight;
  struct Edge *next;
} Edge;

typedef struct {
  unsigned size;
  Edge **edges;
} Graph;

void delete_graph(Graph *g);
void addVertex(Graph *g);
void deleteSelfLoops(Graph *g);
void deleteInvalidEdges(Graph *g);
void printGraph(const Graph *g);
void deleteDirectedEdgeByIndex(Graph *g, unsigned i);
void deleteOutgoingEdges(Graph *g, unsigned v);
void deleteIncomingEdges(Graph *g, unsigned v);
void deleteVertex(Graph *g, unsigned v);
void add_directed_edge(Graph *g, unsigned u, unsigned v);
void add_undirected_edge(Graph *g, unsigned u, unsigned v);
void delete_first_directed_edge(Graph *g, unsigned u, unsigned v);
void delete_first_undirected_edge(Graph *g, unsigned u, unsigned v);
void delete_matching_directed_edges(Graph *g, unsigned u, unsigned v);
void delete_matching_undirected_edges(Graph *g, unsigned u, unsigned v);
void transfer_outgoing_edges(Graph *g, unsigned u, unsigned v);
void transfer_incoming_edges(Graph *g, unsigned u, unsigned v);
void transfer_undirected_edges(Graph *g, unsigned u, unsigned v);
void contract_vertices(Graph *g, unsigned u, unsigned v);
void subdivideEdge(Graph *g, unsigned u, unsigned v);
void add_weighted_directed_edge(Graph *g, unsigned u, unsigned v, double weight);
void add_weighted_undirected_edge(Graph *g, unsigned u, unsigned v, double weight);
void delete_first_weighted_directed_edge(Graph *g, unsigned u, unsigned v, double weight);
void delete_first_weighted_undirected_edge(Graph *g, unsigned u, unsigned v, double weight);
void delete_matching_weighted_directed_edges(Graph *g, unsigned u, unsigned v, double weight);
void delete_matching_weighted_undirected_edges(Graph *g, unsigned u, unsigned v, double weight);
void fill_weighted_adjacency_matrix(const Graph *g, unsigned n, double A[n][n]);
void fill_laplacian_matrix(const Graph *g, unsigned n, double L[n][n]);
void fill_signless_laplacian_matrix(const Graph *g, unsigned n, double Q[n][n]);
void fill_normalized_laplacian_matrix(const Graph *g, unsigned n, double L[n][n]);
void fill_shifted_laplacian_matrix(const Graph *g, unsigned n, double M[n][n]);

bool is_valid(const Graph *g);
bool is_empty(const Graph *g);
bool is_trivial(const Graph *g);
bool is_edgeless(const Graph *g);
bool is_regular(const Graph *g);
bool isComplete(const Graph *g);
bool has_self_loops(const Graph *g);
bool is_balanced(const Graph *g);
bool is_eulerian_directed(const Graph *g);
bool is_eulerian_undirected(const Graph *g);
bool is_eulerian_trail_graph(const Graph *g);
bool is_weakly_connected(const Graph *g);
bool is_strongly_connected(const Graph *g);
bool is_connected(const Graph *g);
bool is_bipartite(const Graph *g);
bool is_cubic_bipartite(const Graph *g);
bool is_undirected(const Graph *g);
bool has_parallel_edges(const Graph *g);
bool is_directed_forest(const Graph *g);
bool is_undirected_forest(const Graph *g);
bool is_directed_tree(const Graph *g);
bool is_undirected_tree(const Graph *g);
bool is_directed_path_graph(const Graph *g);
bool is_undirected_path_graph(const Graph *g);
bool isCycleGraph(const Graph *g);
bool isStarGraph(const Graph *g);
bool is_wheel_graph(const Graph *g);
bool has_isolated_vertices(const Graph *g);
bool is_tournament(const Graph *g);
bool has_negative_weights(const Graph *g);
bool has_infinite_weights(const Graph *g);
bool is_cubic(const Graph *g);
bool has_directed_cycle(const Graph *g);
bool has_undirected_cycle(const Graph *g);
bool has_negative_cycle(const Graph *g);
bool is_pancyclic(const Graph *g);
bool is_self_complementary(const Graph *g);
bool is_chordal(const Graph *g);
bool is_strongly_chordal(const Graph *g);
bool is_chordal_bipartite(const Graph *g);
bool is_perfect(const Graph *g);
bool is_planar(const Graph *g);
bool is_outerplanar(const Graph *g);
bool is_maximal_planar(const Graph *g);
bool is_maximal_outerplanar(const Graph *g);
bool is_self_centered(const Graph *g);
bool is_distance_regular(const Graph *g);
bool has_hamiltonian_path(const Graph *g);
bool hasHamiltonianPathSufficientCondition(const Graph *g);
bool has_hamiltonian_cycle(const Graph *g);
bool is_traceable(const Graph *g);
bool is_hamiltonian(const Graph *g);
bool is_permutation_graph(const Graph *g);
bool is_interval_graph(const Graph *g);
bool has_sources(const Graph *g);
bool has_sinks(const Graph *g);
bool is_panconnected(const Graph *g);
bool is_cactus(const Graph *g);
bool is_split_graph(const Graph *g);
bool is_cograph(const Graph *g);
bool is_comparability_graph(const Graph *g);
bool is_threshold_graph(const Graph *g);
bool is_strongly_regular(const Graph *g);
bool is_claw_free(const Graph *g);
bool is_biconnected(const Graph *g);
bool is_bridge_free(const Graph *g);
bool is_dag(const Graph *g);
bool is_line_graph(const Graph *g);
bool is_series_parallel(const Graph *g);
bool is_triangle_free(const Graph *g);
bool is_simple_undirected(const Graph *g);
bool is_cubic_planar(const Graph *g);
bool is_distance_hereditary(const Graph *g);
bool is_unit_disk_graph(const Graph *g);
bool is_circle_graph(const Graph *g);
bool is_apex_graph(const Graph *g);
bool is_halin_graph(const Graph *g);
bool is_toroidal(const Graph *g);
bool is_ore_graph(const Graph *g);
bool has_induced_net(const Graph *g);
bool is_claw_and_net_free(const Graph *g);

bool is_clique(const Graph *g, const bool *set);
bool is_maximal_clique(const Graph *g, const bool *set);
bool is_maximum_clique(const Graph *g, const bool *set);
bool isIndependentSet(const Graph *g, const bool *set);
bool isVertexCover(const Graph *g, const bool *set);
bool is_dominating_set(const Graph *g, const bool *set);
bool is_total_dominating_set(const Graph *g, const bool *set);
bool is_connected_dominating(const Graph *g, const bool *set);
bool is_independent_dominating(const Graph *g, const bool *set);
bool is_feedback_vertex_set(const Graph *g, const bool *set);
bool is_vertex_cut(const Graph *g, const bool *set);
bool is_resolving_set(const Graph *g, const bool *set);
bool is_bipartite_vertex_subset(const Graph *g, const bool *subset);
bool is_dominated_vertex(const Graph *g, const bool *set, unsigned v);
bool is_totally_dominated_vertex(const Graph *g, const bool *set, unsigned v);
bool is_clique_extension(const Graph *g, const bool *set, unsigned v);
bool is_roman_dominating_set(const Graph *g, const char *set);
bool is_roman_dominated_vertex(const Graph *g, const char *set, unsigned v);
bool is_k_regular(const Graph *g, unsigned k);
bool is_k_connected(const Graph *g, unsigned k);
bool is_k_partite(const Graph *g, unsigned k);
bool is_isolated(const Graph *g, unsigned v);
bool is_source(const Graph *g, unsigned v);
bool is_sink(const Graph *g, unsigned v);
bool is_source_leaf(const Graph *g, unsigned v);
bool is_sink_leaf(const Graph *g, unsigned v);
bool isUniversalSource(const Graph *g, unsigned v);
bool isUniversalSink(const Graph *g, unsigned v);
bool isDirectedLeaf(const Graph *g, unsigned v);
bool is_undirected_leaf(const Graph *g, unsigned v);
bool can_reach_all(const Graph *g, unsigned v);
bool isArticulationVertex(const Graph *g, unsigned v);
bool is_simplicial(const Graph *g, unsigned v);
bool is_simple_vertex(const Graph *g, unsigned v);
bool has_directed_edge(const Graph *g, unsigned u, unsigned v);
bool has_undirected_edge(const Graph *g, unsigned u, unsigned v);
bool has_path(const Graph *g, unsigned u, unsigned v);
bool have_common_neighbors(const Graph *g, unsigned u, unsigned v);
bool is_directed_bridge(const Graph *g, unsigned u, unsigned v);
bool is_undirected_bridge(const Graph *g, unsigned u, unsigned v);
bool is_triangle(const Graph *g, unsigned u, unsigned v, unsigned w);
bool has_weighted_directed_edge(const Graph *g, unsigned u, unsigned v, double weight);
bool has_weighted_undirected_edge(const Graph *g, unsigned u, unsigned v, double weight);
bool dijkstra_shortest_paths(const Graph *g, unsigned v, double dist[], unsigned prev[], unsigned count[]);
bool floyd_warshall_with_paths(const Graph *g, unsigned n, double dist[n][n], unsigned next[n][n]);
bool is_proper_coloring(const Graph *g, const unsigned *coloring);
bool is_proper_edge_coloring(const Graph *g, const unsigned *coloring);
bool is_star_coloring(const Graph *g, const unsigned *coloring);
bool is_acyclic_coloring(const Graph *g, const unsigned *coloring);
bool is_hadwiger_partition(const Graph *g, const unsigned *partition);
bool is_k33_partition(const Graph *g, const unsigned *partition);
bool is_topological_sort(const Graph *g, const unsigned *ordering);
bool is_valid_matching(const Graph *g, const unsigned *matching);
bool is_maximal_matching(const Graph *g, const unsigned *matching);
bool is_perfect_matching(const Graph *g, const unsigned *matching);
bool is_automorphism(const Graph *g, const unsigned *mapping);
bool is_self_complement(const Graph *g, const unsigned *mapping);
bool isWalk(const Graph *g, const unsigned *sequence, unsigned length);
bool is_path(const Graph *g, const unsigned *sequence, unsigned length);
bool isHamiltonianPath(const Graph *g, const unsigned *sequence, unsigned length);
bool isDirectedTrail(const Graph *g, const unsigned *sequence, unsigned length);
bool isUndirectedTrail(const Graph *g, const unsigned *sequence, unsigned length);
bool is_directed_eulerian_path(const Graph *g, const unsigned *sequence, unsigned length);
bool is_undirected_eulerian_path(const Graph *g, const unsigned *sequence, unsigned length);
bool isDirectedCycle(const Graph *g, const unsigned *sequence, unsigned length);
bool is_simple_directed_cycle(const Graph *g, const unsigned *sequence, unsigned length);
bool is_simple_undirected_cycle(const Graph *g, const unsigned *sequence, unsigned length);
bool is_hamiltonian_cycle(const Graph *g, const unsigned *sequence, unsigned length);
bool isDirectedCircuit(const Graph *g, const unsigned *sequence, unsigned length);
bool isUndirectedCircuit(const Graph *g, const unsigned *sequence, unsigned length);
bool hasConstantWeights(const Graph *g, double x);
bool isDense(const Graph *g, double threshold);
bool is_fractional_vertex_cover(const Graph *g, const double *cover);
bool is_spanning_subgraph(const Graph *subgraph, const Graph *g);
bool is_spanning_directed_tree(const Graph *tree, const Graph *g);
bool is_spanning_undirected_tree(const Graph *tree, const Graph *g);
bool is_isomorphic(const Graph *g1, const Graph *g2);
bool has_subgraph(const Graph *subgraph, const Graph *g);
bool has_induced_subgraph(const Graph *subgraph, const Graph *g);
bool is_isomorphism(const Graph *g1, const Graph *g2, const unsigned *mapping);

bool *graphCenter(const Graph *g);
bool *graphPeriphery(const Graph *g);
bool *find_articulation_points(const Graph *g);
bool *find_maximum_clique(const Graph *g);
bool *findApproximatedMaximumClique(const Graph *g);
bool *get_isolated_vertices(const Graph *g);
bool *get_sources(const Graph *g);
bool *get_sinks(const Graph *g);
bool *find_minimum_vertex_cover(const Graph *g);
bool *findApproximatedMinimumVertexCover(const Graph *g);
bool *getSelfLoops(const Graph *g);
bool *find_maximal_independent_set(const Graph *g);
bool *find_maximum_independent_set(const Graph *g);
bool *find_feedback_vertex_set(const Graph *g);
bool *findVertexCut(const Graph *g);
bool *find_minimum_dominating_set(const Graph *g);
bool *find_total_dominating_set(const Graph *g);
bool *find_connected_dominating_set(const Graph *g);
bool *find_resolving_set(const Graph *g);
bool *findCriticalNodesAttack(const Graph *g, unsigned k);
bool *getInNeighbors(const Graph *g, unsigned v);
bool *getOutNeighbors(const Graph *g, unsigned v);
bool *getVerticesReachableFrom(const Graph *g, unsigned v);
bool *getVerticesThatCanReach(const Graph *g, unsigned v);
bool *getCommonNeighbors(const Graph *g, unsigned u, unsigned v);
bool *get_local_vertex_cut(const Graph *g, unsigned u, unsigned v);
bool *find_smallest_vertex_subset(const Graph *g, bool (*predicate)(const Graph *, const bool *));
bool *find_largest_vertex_subset(const Graph *g, bool (*predicate)(const Graph *, const bool *));

bool **create_adjacency_matrix(const Graph *g);
bool **create_simple_adjacency_matrix(const Graph *g);
bool **findEdgeCut(const Graph *g);
bool **find_local_edge_cut(const Graph *g, unsigned u, unsigned v);

char *find_roman_dominating_set(const Graph *g);
char *graph_to_string(const Graph *g);
char *graph_to_canonical_string(const Graph *g);
char *mapped_graph_to_string(const Graph *g, const unsigned *map);

unsigned getSize(const Graph *g);
unsigned count_directed_edges(const Graph *g);
unsigned count_undirected_edges(const Graph *g);
unsigned countSelfLoops(const Graph *g);
unsigned countTriangles(const Graph *g);
unsigned count_sources(const Graph *g);
unsigned count_sinks(const Graph *g);
unsigned count_source_leaves(const Graph *g);
unsigned count_sink_leaves(const Graph *g);
unsigned countUndirectedLeaves(const Graph *g);
unsigned count_parallel_edges(const Graph *g);
unsigned count_isolated_vertices(const Graph *g);
unsigned count_weakly_connected_components(const Graph *g);
unsigned count_strongly_connected_components(const Graph *g);
unsigned count_components(const Graph *g);
unsigned calculate_maximum_component_size(const Graph *g);
unsigned getFirstActiveVertex(const Graph *g);
unsigned calculate_wiener_index(const Graph *g);
unsigned calculate_wiener_polarity_index(const Graph *g);
unsigned calculate_hosoya_index(const Graph *g);
unsigned countInvalidEdges(const Graph *g);
unsigned calculate_directed_unweighted_girth(const Graph *g);
unsigned calculate_undirected_unweighted_girth(const Graph *g);
unsigned calculateUnweightedRadius(const Graph *g);
unsigned calculateUnweightedDiameter(const Graph *g);
unsigned count_spanning_trees(const Graph *g);
unsigned calculate_chromatic_number(const Graph *g);
unsigned calculate_chromatic_index(const Graph *g);
unsigned calculate_star_chromatic_number(const Graph *g);
unsigned calculate_acyclic_chromatic_number(const Graph *g);
unsigned calculate_list_chromatic_number(const Graph *g);
unsigned calculate_clique_number(const Graph *g);
unsigned calculateTreewidth(const Graph *g);
unsigned calculateDirectedEdgeConnectivity(const Graph *g);
unsigned calculateDegeneracy(const Graph *g);
unsigned calculate_vertex_connectivity(const Graph *g);
unsigned calculate_edge_connectivity(const Graph *g);
unsigned count_automorphisms(const Graph *g);
unsigned calculate_vertex_frustration_number(const Graph *g);
unsigned calculate_edge_frustration_number(const Graph *g);
unsigned calculate_independence_number(const Graph *g);
unsigned calculate_dominating_number(const Graph *g);
unsigned calculate_vertex_cover_number(const Graph *g);
unsigned calculate_pathwidth(const Graph *g);
unsigned calculateCliqueWidth(const Graph *g);
unsigned calculate_carving_width(const Graph *g);
unsigned calculate_cutwidth(const Graph *g);
unsigned calculate_feedback_vertex_set_number(const Graph *g);
unsigned calculate_feedback_arc_set_number(const Graph *g);
unsigned find_source(const Graph *g);
unsigned find_sink(const Graph *g);
unsigned calculate_graph_integrity(const Graph *g);
unsigned calculate_cycle_rank(const Graph *g);
unsigned count_simple_cycles(const Graph *g);
unsigned calculate_boxicity(const Graph *g);
unsigned calculate_domatic_number(const Graph *g);
unsigned calculate_odd_girth(const Graph *g);
unsigned calculate_arboricity(const Graph *g);
unsigned count_bridges(const Graph *g);
unsigned calculate_matching_number(const Graph *g);
unsigned calculate_edge_cover_number(const Graph *g);
unsigned calculate_graph_bandwidth(const Graph *g);
unsigned calculate_circumference(const Graph *g);
unsigned calculate_hadwiger_number(const Graph *g);
unsigned calculate_twin_width(const Graph *g);
unsigned get_minimum_degree(const Graph *g);
unsigned get_maximum_degree(const Graph *g);
unsigned calculate_independent_domination_number(const Graph *g);
unsigned calculate_szeged_index(const Graph *g);
unsigned calculate_padmakar_ivan_index(const Graph *g);

unsigned countSelfLoopsAtVertex(const Graph *g, unsigned v);
unsigned get_out_degree(const Graph *g, unsigned v);
unsigned getInDegree(const Graph *g, unsigned v);
unsigned getDegree(const Graph *g, unsigned v);
unsigned calculateUnweightedEccentricity(const Graph *g, unsigned v);
unsigned countSimpleCyclesThroughVertex(const Graph *g, unsigned v);
unsigned count_in_neighbors(const Graph *g, unsigned v);
unsigned count_out_neighbors(const Graph *g, unsigned v);
unsigned count_neighbors(const Graph *g, unsigned v);
unsigned calculate_vertex_h_index(const Graph *g, unsigned v);
unsigned get_neighbor(const Graph *g, unsigned v, unsigned i);
unsigned get_neighborhood_size(const Graph *g, unsigned v, unsigned k);
unsigned count_common_neighbors(const Graph *g, unsigned u, unsigned v);
unsigned count_shortest_paths(const Graph *g, unsigned u, unsigned v);
unsigned calculate_unweighted_distance(const Graph *g, unsigned u, unsigned v);
unsigned count_matching_edges(const Graph *g, unsigned u, unsigned v);
unsigned calculate_local_vertex_connectivity(const Graph *g, unsigned u, unsigned v);
unsigned calculate_local_edge_connectivity(const Graph *g, unsigned u, unsigned v);
unsigned countWalks(const Graph *g, unsigned u, unsigned v);
unsigned countPaths(const Graph *g, unsigned u, unsigned v);
unsigned countDirectedTrails(const Graph *g, unsigned u, unsigned v);
unsigned countUndirectedTrails(const Graph *g, unsigned u, unsigned v);
unsigned countSimpleCyclesThroughEdge(const Graph *g, unsigned u, unsigned v);
unsigned count_matching_weighted_edges(const Graph *g, unsigned u, unsigned v, double weight);
unsigned get_unweighted_edge_occurrence(const Graph *g, unsigned v, const Edge *e);
unsigned get_weighted_edge_occurrence(const Graph *g, unsigned v, const Edge *e);
unsigned calculate_cut_size(const Graph *g, const bool *set);
unsigned calculate_bandwidth(const Graph *g, const unsigned *ordering);
unsigned calculate_layout_pathwidth(const Graph *g, const unsigned *ordering);
unsigned count_subgraph_isomorphisms(const Graph *subgraph, const Graph *g);
unsigned count_induced_subgraph_isomorphisms(const Graph *subgraph, const Graph *g);

unsigned *get_in_degrees(const Graph *g);
unsigned *get_out_degrees(const Graph *g);
unsigned *get_degrees(const Graph *g);
unsigned *get_in_degree_distribution(const Graph *g);
unsigned *get_out_degree_distribution(const Graph *g);
unsigned *findGreedyVertexColoring(const Graph *g);
unsigned *find_optimal_vertex_coloring(const Graph *g);
unsigned *find_welch_powell_graph_coloring(const Graph *g);
unsigned *find_greedy_edge_coloring(const Graph *g);
unsigned *find_optimal_edge_coloring(const Graph *g);
unsigned *get_weakly_connected_components(const Graph *g);
unsigned *get_strongly_connected_components(const Graph *g);
unsigned *get_strongly_connected_components_by_tarjan(const Graph *g);
unsigned *get_topological_sort(const Graph *g);
unsigned *find_maximum_unweighted_matching(const Graph *g);
unsigned *find_maximum_weighted_matching(const Graph *g);
unsigned *find_maximum_bipartite_matching(const Graph *g);
unsigned *find_minimum_edge_cover(const Graph *g);
unsigned *findApproximatedMinimumEdgeCover(const Graph *g);
unsigned *calculate_core_decomposition(const Graph *g);
unsigned *findCommunities(const Graph *g);
unsigned *findKTrusses(const Graph *g);
unsigned *find_degeneracy_ordering(const Graph *g);
unsigned *calculate_clique_peeling(const Graph *g);
unsigned *calculate_unweighted_eccentricity_distribution(const Graph *g);
unsigned *find_k_cores_distribution(const Graph *g);
unsigned *find_tsp_tour(const Graph *g);
unsigned *get_condensation_dag_ordering(const Graph *g);
unsigned *find_minimum_vertex_coloring(const Graph *g, bool (*predicate)(const Graph *, const unsigned *));
unsigned *calculateUnweightedDistances(const Graph *g, unsigned v);
unsigned *get_pre_order_sort(const Graph *g, unsigned v);
unsigned *get_post_order_sort(const Graph *g, unsigned v);
unsigned *get_breadth_first_sort(const Graph *g, unsigned v);
unsigned *calculate_graphlet_degree_vector(const Graph *g, unsigned v);
unsigned *findChinesePostmanTour(const Graph *g, unsigned *length);
unsigned *find_eulerian_path_or_circuit(const Graph *g, unsigned *length);
unsigned *get_shortest_path(const Graph *g, unsigned u, unsigned v);
unsigned *find_isomorphic_mapping(const Graph *g1, const Graph *g2);

unsigned **create_unweighted_adjacency_matrix(const Graph *g);
unsigned **calculate_all_pairs_unweighted_distances(const Graph *g);
unsigned **find_minimal_automorphism_generators(const Graph *g);

double getMinimumWeight(const Graph *g);
double getMaximumWeight(const Graph *g);
double sumWeights(const Graph *g);
double calculateWeightedRadius(const Graph *g);
double calculateWeightedDiameter(const Graph *g);
double calculate_density(const Graph *g);
double calculateAverageClusteringCoefficient(const Graph *g);
double calculate_directed_weighted_girth(const Graph *g);
double calculate_undirected_weighted_girth(const Graph *g);
double calculate_ford_fulkerson_min_cut(const Graph *g);
double calculate_stoer_wagner_min_cut(const Graph *g);
double calculate_brute_force_min_cut(const Graph *g);
double calculate_min_cut(const Graph *g);
double calculate_graph_energy(const Graph *g);
double calculate_estrada_index(const Graph *g);
double calculate_natural_connectivity(const Graph *g);
double calculateAssortativityCoefficient(const Graph *g);
double calculate_algebraic_connectivity(const Graph *g);
double calculate_global_efficiency(const Graph *g);
double calculate_effective_graph_resistance(const Graph *g);
double calculateRandicIndex(const Graph *g);
double calculateZagrebIndex(const Graph *g);
double calculateSecondZagrebIndex(const Graph *g);
double calculate_percolation_threshold(const Graph *g);
double calculateCorePeripheralScore(const Graph *g);
double calculate_symmetry_ratio(const Graph *g);
double calculate_vulnerability_index(const Graph *g);
double calculate_graph_tenacity(const Graph *g);
double calculate_scattering_number(const Graph *g);
double calculate_balaban_j_index(const Graph *g);
double calculate_harary_index(const Graph *g);
double calculate_von_neumann_entropy(const Graph *g);
double calculate_tsp_tour_weight(const Graph *g);
double calculate_fractional_chromatic_number(const Graph *g);
double calculate_fractional_chromatic_index(const Graph *g);
double calculate_fractional_clique_number(const Graph *g);
double calculate_spectral_radius(const Graph *g);
double calculate_laplacian_spectral_radius(const Graph *g);
double calculate_average_degree(const Graph *g);
double calculate_laplacian_energy(const Graph *g);
double calculate_kirchhoff_index(const Graph *g);
double calculate_sombor_index(const Graph *g);
double calculate_resistance_diameter(const Graph *g);
double calculate_hyper_wiener_index(const Graph *g);
double calculate_schultz_index(const Graph *g);
double calculate_gutman_index(const Graph *g);

double calculateWeightedEccentricity(const Graph *g, unsigned v);
double getNormalizedInDegree(const Graph *g, unsigned v);
double getNormalizedOutDegree(const Graph *g, unsigned v);
double calculateLocalClusteringCoefficient(const Graph *g, unsigned v);
double sum_in_weights(const Graph *g, unsigned v);
double sum_out_weights(const Graph *g, unsigned v);
double calculate_vertex_flow_vitality(const Graph *g, unsigned v);
double calculate_burts_constraint(const Graph *g, unsigned v);
double calculate_local_efficiency(const Graph *g, unsigned v);
double get_first_edge_weight(const Graph *g, unsigned u, unsigned v);
double get_minimum_edge_weight(const Graph *g, unsigned u, unsigned v);
double sum_edge_weights(const Graph *g, unsigned u, unsigned v);
double calculate_weighted_distance(const Graph *g, unsigned u, unsigned v);
double calculate_edmonds_karp_maximum_flow(const Graph *g, unsigned u, unsigned v);
double calculate_direct_investment(const Graph *g, unsigned u, unsigned v);
double calculate_indirect_investment(const Graph *g, unsigned u, unsigned v);
double calculate_hitting_time(const Graph *g, unsigned u, unsigned v);
double calculate_commute_time(const Graph *g, unsigned u, unsigned v);
double calculate_cosine_similarity(const Graph *g, unsigned u, unsigned v);
double calculate_resistance_distance(const Graph *g, unsigned u, unsigned v);
double calculateSubgraphDensity(const Graph *g, const bool *set);
double calculateConductance(const Graph *g, const bool *set);
double calculateNormalizedCut(const Graph *g, const bool *set);
double calculate_modularity(const Graph *g, const unsigned *partition);
double calculatePathWeight(const Graph *g, const unsigned *path, unsigned length);

double *calculate_degree_centrality(const Graph *g);
double *calculate_closeness_centrality(const Graph *g);
double *calculateBetweennessCentrality(const Graph *g);
double *calculate_harmonic_centrality(const Graph *g);
double *calculate_subgraph_centrality(const Graph *g);
double *calculateLoadCentrality(const Graph *g);
double *calculate_information_centrality(const Graph *g);
double *calculate_eigenvector_centrality(const Graph *g);
double *calculate_random_walk_betweenness_centrality(const Graph *g);
double *calculate_coreness_centrality(const Graph *g);
double *calculate_pagerank_centrality(const Graph *g);
double *calculate_laplacian_spectrum(const Graph *g);
double *calculate_normalized_laplacian_spectrum(const Graph *g);
double *calculate_distance_laplacian_spectrum(const Graph *g);
double *calculate_signless_laplacian_spectrum(const Graph *g);
double *find_minimum_fractional_vertex_cover_by_backtracking(const Graph *g);
double *find_minimum_fractional_vertex_cover_by_bipartite_matching(const Graph *g);
double *calculate_chromatic_polynomial(const Graph *g);
double *calculate_characteristic_polynomial(const Graph *g);
double *calculate_independence_polynomial(const Graph *g);
double *calculate_clique_polynomial(const Graph *g);
double *calculate_matching_polynomial(const Graph *g);
double *calculate_reliability_polynomial(const Graph *g);
double *calculate_eccentricity_centrality(const Graph *g);
double *calculate_radiality_centrality(const Graph *g);
double *calculateBellmanFord(const Graph *g, unsigned v);
double *calculate_weighted_distances(const Graph *g, unsigned v);

double (*calculate_graph_layout(const Graph *g, unsigned iterations))[2];

double **calculate_all_pairs_weighted_distances(const Graph *g);
double **calculate_all_pairs_weighted_distances_by_floyd_warshall(const Graph *g);
double **calculate_all_pairs_weighted_distances_by_johnson(const Graph *g);
double **calculate_jaccard_coefficient_matrix(const Graph *g);
double **calculate_adamic_adar_index(const Graph *g);
double **calculate_preferential_attachment(const Graph *g);
double **calculate_ollivier_ricci_curvature(const Graph *g);
double **calculate_forman_ricci_curvature(const Graph *g);
double **calculate_resource_allocation_index(const Graph *g);
double **create_directed_normalized_laplacian_matrix(const Graph *g);
double **create_undirected_normalized_laplacian_matrix(const Graph *g);
double **create_seidel_adjacency_matrix(const Graph *g);
double **calculate_cosine_similarity_matrix(const Graph *g);
double **calculate_lewis_weights(const Graph *g);
double **calculate_tutte_polynomial(const Graph *g);

double complex *calculate_adjacency_spectrum(const Graph *g);
double complex *calculate_ihara_zeta_function_poles(const Graph *g, unsigned *count);

Graph *create_claw_graph(void);
Graph *create_diamond_graph(void);
Graph *create_bull_graph(void);
Graph *create_house_graph(void);
Graph *create_gem_graph(void);
Graph *create_petersen_graph(void);
Graph *create_icosahedral_graph(void);
Graph *create_dodecahedral_graph(void);
Graph *string_to_graph(const char *string);
Graph *create_graph(unsigned n);
Graph *create_directed_path(unsigned n);
Graph *create_undirected_path(unsigned n);
Graph *create_cycle_graph(unsigned n);
Graph *create_star_graph(unsigned n);
Graph *create_wheel_graph(unsigned n);
Graph *createComplete(unsigned n);
Graph *create_hypercube(unsigned n);
Graph *create_prism_graph(unsigned n);
Graph *create_moebius_ladder(unsigned n);
Graph *create_fan_graph(unsigned n);
Graph *create_grid_graph(unsigned rows, unsigned cols);
Graph *create_complete_bipartite(unsigned m, unsigned n);
Graph *create_barabasi_albert(unsigned n, unsigned m);
Graph *create_kneser_graph(unsigned n, unsigned k);
Graph *create_generalized_petersen(unsigned n, unsigned k);
Graph *create_random(unsigned n, double p, bool directed, bool weighted);

Graph *copy_graph(const Graph *g);
Graph *createTranspose(const Graph *g);
Graph *createUnweighted(const Graph *g);
Graph *createUndirected(const Graph *g);
Graph *create_complement(const Graph *g);
Graph *create_complement_undirected(const Graph *g);
Graph *createDirectedLine(const Graph *g);
Graph *createUndirectedLine(const Graph *g);
Graph *createUnderlying(const Graph *g);
Graph *find_minimum_spanning_tree_by_kruskal(const Graph *g);
Graph *find_minimum_spanning_tree_by_prim(const Graph *g);
Graph *find_minimum_spanning_forest(const Graph *g);
Graph *find_maximum_spanning_tree(const Graph *g);
Graph *create_directed_barycentric_subdivision(const Graph *g);
Graph *create_undirected_barycentric_subdivision(const Graph *g);
Graph *createTransitiveClosure(const Graph *g);
Graph *find_feedback_arc_set(const Graph *g);
Graph *find_greedy_feedback_arc_set(const Graph *g);
Graph *find_undirected_unweighted_feedback_edge_set(const Graph *g);
Graph *create_cactus_graph(const Graph *g);
Graph *createDualGraph(const Graph *g);
Graph *createBipartiteDoubleCover(const Graph *g);
Graph *create_strongly_connected_components_quotient(const Graph *g);
Graph *createDualHypergraphProjection(const Graph *g);
Graph *create_clique_graph(const Graph *g);
Graph *create_gomory_hu_tree(const Graph *g);
Graph *create_tree_decomposition(const Graph *g);
Graph *create_block_cut_tree(const Graph *g);
Graph *find_directed_bridges(const Graph *g);
Graph *find_undirected_bridges(const Graph *g);
Graph *create_transitive_reduction(const Graph *g);
Graph *create_mycielskian(const Graph *g);

Graph *createPower(const Graph *g, unsigned k);
Graph *create_graph_without_vertex(const Graph *g, unsigned v);
Graph *get_minimum_spanning_arborescence(const Graph *g, unsigned v);
Graph *createVertexSubgraph(const Graph *g, const bool *set);
Graph *createEdgeSubgraph(const Graph *g, const bool *set);
Graph *create_induced_subgraph(const Graph *g, const bool *set);
Graph *createUnion(const Graph *g1, const Graph *g2);
Graph *createDisjointUnion(const Graph *g1, const Graph *g2);
Graph *create_cartesian_product(const Graph *g1, const Graph *g2);
Graph *createTensorProduct(const Graph *g1, const Graph *g2);
Graph *createLexicographicalProduct(const Graph *g1, const Graph *g2);
Graph *createStrongProduct(const Graph *g1, const Graph *g2);
Graph *createRootedProduct(const Graph *g1, const Graph *g2);
Graph *create_modular_product(const Graph *g1, const Graph *g2);
Graph *create_corona_product(const Graph *g1, const Graph *g2);
Graph *create_join(const Graph *g1, const Graph *g2);

int main();



void free_bool_matrix(unsigned rows, bool **matrix) {
  if (!matrix) return;
  for (unsigned i = 0; i < rows; i++) free(matrix[i]);
  free(matrix);
}

void sort_unsigned_descending(unsigned n, unsigned arr[n]) {
  for (unsigned i = 0; i < n; i++) {
    unsigned max_idx = i;
    for (unsigned j = i + 1; j < n; j++) {
      if (arr[j] > arr[max_idx]) max_idx = j;
    }
    unsigned tmp = arr[i];
    arr[i] = arr[max_idx];
    arr[max_idx] = tmp;
  }
}

void free_unsigned_matrix(unsigned rows, unsigned **matrix) {
  if (!matrix) return;

  for (unsigned i = 0; i < rows; i++) {
    free(matrix[i]);
  }
  free(matrix);
}

void swap_unsigned(unsigned *a, unsigned *b) {
  if (!a || !b) return;
  unsigned t = *a;
  *a = *b;
  *b = t;
}

bool next_subset(unsigned n, bool s[n]) {
  if (!s) return false;
  for (unsigned i = 0; i < n; i++)
    if (!(s[i] = !s[i]))
      return true;
  return false;
}

bool next_partition(unsigned n, unsigned k, unsigned partition[n]) {
    if (n == 0 || k == 0) return false;

    for (unsigned i = n; i > 0; i--) {
        unsigned idx = i - 1;
        unsigned max_prefix = 0;
        for (unsigned j = 0; j < idx; j++) {
            if (partition[j] > max_prefix) max_prefix = partition[j];
        }

        unsigned limit = max_prefix + 1;
        if (limit >= k) limit = k - 1;

        if (partition[idx] < limit) {
            partition[idx]++;
            for (unsigned j = idx + 1; j < n; j++) {
                partition[j] = 0;
            }
            return true;
        }
    }

    return false;
}

bool next_permutation(unsigned n, unsigned p[n]) {
  if (n < 2 || !p) return false;
  unsigned i = n - 1;
  while (i > 0 && p[i - 1] >= p[i]) i--;
  if (i == 0) return false;
  unsigned j = n - 1;
  while (p[j] <= p[i - 1]) j--;
  swap_unsigned(&p[i - 1], &p[j]);
  for (unsigned l = i, r = n - 1; l < r; l++, r--) swap_unsigned(&p[l], &p[r]);
  return true;
}

bool is_valid_permutation(unsigned n, const unsigned p[n]) {
  if (n == 0) return true;
  if (!p) return false;

  bool seen[n] = {};

  for (unsigned i = 0; i < n; i++) {
    if (p[i] >= n || seen[p[i]]) return false;
    seen[p[i]] = true;
  }
  return true;
}

bool equal_unsigned_arrays(unsigned n, const unsigned a[n], const unsigned b[n]) {
  if (n == 0) return true;
  if (!a || !b) return false;
  for (unsigned i = 0; i < n; i++)
    if (a[i] != b[i])
      return false;
  return true;
}

bool uf_union(unsigned parent[], unsigned i, unsigned j) {
  unsigned root_i = uf_find(parent, i);
  unsigned root_j = uf_find(parent, j);

  if (root_i == root_j) {
    return false;
  }

  parent[root_i] = root_j;
  return true;
}

[[nodiscard]] bool **allocate_false_matrix(unsigned m, unsigned n) {
  bool **matrix = malloc(m * sizeof(bool *));
  if (!matrix) return nullptr;
  for (unsigned i = 0; i < m; i++) {
    matrix[i] = calloc(n, sizeof(bool));
    if (!matrix[i]) {
      for (unsigned j = 0; j < i; j++) free(matrix[j]);
      free(matrix);
      return nullptr;
    }
  }
  return matrix;
}

unsigned count_subset_elements(unsigned n, const bool set[n]) {
  if (n == 0 || !set) return 0;
  unsigned size = 0;
  for (unsigned i = 0; i < n; i++)
    if (set[i])
      size++;
  return size;
}



unsigned calculate_hadamard_denominator_bound(unsigned n) {
  unsigned bound = 1;
  for (unsigned i = 0; i < (n + 1) / 2; i++) bound *= (n + 1);
  return bound;
}

unsigned unsignedMinimum(unsigned a, unsigned b) {
  return a <= b ? a : b;
}

unsigned unsignedMaximum(unsigned a, unsigned b) {
  return a >= b ? a : b;
}

unsigned get_max_array_value(unsigned n, const unsigned arr[n]) {
  if (!arr || n == 0) return 0;
  unsigned max = arr[0];
  for (unsigned i = 1; i < n; i++)
    if (arr[i] > max) max = arr[i];
  return max;
}

unsigned count_matched_edges(unsigned n, const unsigned matching[n]) {
  if (!matching) return 0;
  unsigned count = 0;
  for (unsigned v = 0; v < n; v++)
    if (matching[v] < n && matching[v] > v)
      count++;
  return count;
}

unsigned count_used_colors(unsigned n, const unsigned coloring[n]) {
  if (!n || !coloring) return 0;

  unsigned count = 0;
  for (unsigned i = 0; i < n; i++) {
    bool seen = false;
    for (unsigned j = 0; j < i; j++)
      if (coloring[j] == coloring[i]) {
        seen = true;
        break;
      }
    if (!seen) count++;
  }

  return count;
}

unsigned uf_find(unsigned parent[], unsigned i) {
  if (parent[i] != i) {
    parent[i] = uf_find(parent, parent[i]);
  }
  return parent[i];
}

[[nodiscard]] unsigned **allocate_unsigned_zero_matrix(unsigned m, unsigned n) {
  unsigned **matrix = malloc(m * sizeof(unsigned *));
  if (!matrix) return nullptr;
  for (unsigned i = 0; i < m; i++) {
    matrix[i] = calloc(n, sizeof(unsigned));
    if (!matrix[i]) {
      for (unsigned j = 0; j < i; j++) free(matrix[j]);
      free(matrix);
      return nullptr;
    }
  }
  return matrix;
}



void sort_doubles_ascending(unsigned n, double arr[n]) {
  if (!arr) return;
  for (unsigned i = 0; i + 1 < n; i++) {
    unsigned min_idx = i;
    for (unsigned j = i + 1; j < n; j++)
      if (arr[j] < arr[min_idx])
        min_idx = j;
    if (min_idx != i) {
      double tmp = arr[i];
      arr[i] = arr[min_idx];
      arr[min_idx] = tmp;
    }
  }
}

void jacobi_eigenvalues(unsigned n, double A[n][n], double evals[n]) {
  if (n > 0 && (!A || !evals)) return;
  for (unsigned iter = 0; iter < 5000; iter++) {
    unsigned p = 0, q = 1;
    double max_val = 0;
    for (unsigned i = 0; i < n; i++)
      for (unsigned j = i + 1; j < n; j++)
        if (fabs(A[i][j]) > max_val) {
          max_val = fabs(A[i][j]);
          p = i;
          q = j;
        }
    if (max_val < 1e-12) break;
    double phi = 0.5 * atan2(2 * A[p][q], A[q][q] - A[p][p]);
    double c = cos(phi), s = sin(phi);
    double app = A[p][p], aqq = A[q][q], apq = A[p][q];
    A[p][p] = c * c * app - 2 * s * c * apq + s * s * aqq;
    A[q][q] = s * s * app + 2 * s * c * apq + c * c * aqq;
    A[p][q] = A[q][p] = 0;
    for (unsigned r = 0; r < n; r++)
      if (r != p && r != q) {
        double arp = c * A[r][p] - s * A[r][q];
        double arq = s * A[r][p] + c * A[r][q];
        A[r][p] = A[p][r] = arp;
        A[r][q] = A[q][r] = arq;
      }
  }
  for (unsigned i = 0; i < n; i++) evals[i] = A[i][i];
  for (unsigned i = 0; i < n; i++)
    for (unsigned j = i + 1; j < n; j++)
      if (evals[j] < evals[i]) {
        double t = evals[i];
        evals[i] = evals[j];
        evals[j] = t;
      }
}

void qr_eigenvalues(unsigned n, const double complex A[n][n], double complex evals[n]) {
  if (n == 0 || !A || !evals) return;
  double complex c[n + 1] = {}, B[n][n] = {}, T[n][n];
  c[n] = 1;
  for (unsigned i = 0; i < n; i++) B[i][i] = 1;
  for (unsigned step = 1; step <= n; step++) {
    double complex trace = 0;
    for (unsigned i = 0; i < n; i++)
      for (unsigned j = 0; j < n; j++) {
        T[i][j] = 0;
        for (unsigned k = 0; k < n; k++) T[i][j] += A[i][k] * B[k][j];
        if (i == j) trace += T[i][j];
      }
    c[n - step] = -trace / step;
    for (unsigned i = 0; i < n; i++)
      for (unsigned j = 0; j < n; j++)
        B[i][j] = T[i][j] + (i == j ? c[n - step] : 0);
  }
  for (unsigned i = 0; i < n; i++) evals[i] = cpow(0.4 + 0.9 * I, i);
  for (int iter = 0; iter < 2000; iter++)
    for (unsigned i = 0; i < n; i++) {
      double complex num = 0, denom = 1;
      for (int k = n; k >= 0; k--) num = num * evals[i] + c[k];
      for (unsigned j = 0; j < n; j++)
        if (i != j && cabs(evals[i] - evals[j]) > 0) denom *= evals[i] - evals[j];
      evals[i] -= num / denom;
    }
}

void qr_real_eigenvalues(unsigned n, const double A[n][n], double evals[n]) {
  double complex C[n][n], cevals[n];
  for (unsigned i = 0; i < n; i++)
    for (unsigned j = 0; j < n; j++)
      C[i][j] = A[i][j];
  qr_eigenvalues(n, C, cevals);
  for (unsigned i = 0; i < n; i++) evals[i] = creal(cevals[i]);
  for (unsigned i = 0; i < n; i++)
    for (unsigned j = i + 1; j < n; j++)
      if (evals[j] < evals[i]) {
        double t = evals[i];
        evals[i] = evals[j];
        evals[j] = t;
      }
}

void compute_symmetric_eigenvalues(unsigned n, double matrix[n][n], double eigenvalues[n]) {
  if (n == 0) return;

  double a[n][n];
  for (unsigned i = 0; i < n; i++)
    for (unsigned j = 0; j < n; j++)
      a[i][j] = matrix[i][j];

  const unsigned max_sweeps = 100;
  const double eps = 1e-12;

  for (unsigned sweep = 0; sweep < max_sweeps; sweep++) {
    unsigned p = 0;
    unsigned q = 1;
    double max_off = 0.0;

    for (unsigned i = 0; i < n; i++)
      for (unsigned j = i + 1; j < n; j++) {
        double val = fabs(a[i][j]);
        if (val > max_off) {
          max_off = val;
          p = i;
          q = j;
        }
      }

    if (max_off <= eps) break;

    double app = a[p][p];
    double aqq = a[q][q];
    double apq = a[p][q];

    double theta = 0.5 * atan2(2.0 * apq, aqq - app);
    double c = cos(theta);
    double s = sin(theta);

    for (unsigned i = 0; i < n; i++)
      if (i != p && i != q) {
        double aip = a[i][p];
        double aiq = a[i][q];
        a[i][p] = a[p][i] = c * aip - s * aiq;
        a[i][q] = a[q][i] = s * aip + c * aiq;
      }

    a[p][p] = c * c * app - 2.0 * s * c * apq + s * s * aqq;
    a[q][q] = s * s * app + 2.0 * s * c * apq + c * c * aqq;
    a[p][q] = a[q][p] = 0.0;
  }

  for (unsigned i = 0; i < n; i++)
    eigenvalues[i] = a[i][i];

  // Sort eigenvalues in ascending order
  for (unsigned i = 0; i < n; i++)
    for (unsigned j = i + 1; j < n; j++)
      if (eigenvalues[j] < eigenvalues[i]) {
        double tmp = eigenvalues[i];
        eigenvalues[i] = eigenvalues[j];
        eigenvalues[j] = tmp;
      }
}

bool solve_linear_system(unsigned n, const double A[n][n], const double b[n], double x[n]) {
  if (n == 0) {
    return true;
  }

  // Build the augmented matrix [A | b]
  double M[n][n + 1];
  for (unsigned i = 0; i < n; i++) {
    for (unsigned j = 0; j < n; j++) {
      M[i][j] = A[i][j];
    }
    M[i][n] = b[i];
  }

  // Forward elimination with partial pivoting
  for (unsigned col = 0; col < n; col++) {
    unsigned pivot_row = col;
    for (unsigned row = col + 1; row < n; row++) {
      if (fabs(M[row][col]) > fabs(M[pivot_row][col])) {
        pivot_row = row;
      }
    }

    // Check if the matrix is singular
    if (fabs(M[pivot_row][col]) < 1e-12) {
      return false;
    }

    // Swap current row with pivot row
    if (pivot_row != col) {
      for (unsigned j = col; j <= n; j++) {
        double temp = M[col][j];
        M[col][j] = M[pivot_row][j];
        M[pivot_row][j] = temp;
      }
    }

    // Eliminate entries below the pivot
    for (unsigned row = col + 1; row < n; row++) {
      double factor = M[row][col] / M[col][col];
      for (unsigned j = col; j <= n; j++) {
        M[row][j] -= factor * M[col][j];
      }
    }
  }

  // Back substitution
  for (unsigned i = n; i-- > 0;) {
    double sum = M[i][n];
    for (unsigned j = i + 1; j < n; j++) {
      sum -= M[i][j] * x[j];
    }
    x[i] = sum / M[i][i];
  }

  return true;
}

bool invert_matrix(unsigned n, const double A[n][n], double inv[n][n]) {
  for (unsigned j = 0; j < n; j++) {
    double e[n], x[n];
    for (unsigned i = 0; i < n; i++) e[i] = (i == j) ? 1.0 : 0.0;
    if (!solve_linear_system(n, A, e, x)) return false;
    for (unsigned i = 0; i < n; i++) inv[i][j] = x[i];
  }
  return true;
}

void multiply_matrices(unsigned n, const double A[n][n], const double B[n][n], double C[n][n]) {
  double temp[n][n];

  for (unsigned i = 0; i < n; i++) {
    for (unsigned j = 0; j < n; j++) {
      double sum = 0.0;
      for (unsigned k = 0; k < n; k++) {
        sum += A[i][k] * B[k][j];
      }
      temp[i][j] = sum;
    }
  }

  for (unsigned i = 0; i < n; i++) {
    for (unsigned j = 0; j < n; j++) {
      C[i][j] = temp[i][j];
    }
  }
}

void free_matrix(unsigned m, double **matrix) {
  if (!matrix) return;
  for (unsigned i = 0; i < m; i++) free(matrix[i]);
  free(matrix);
}

double calculate_euclidean_norm(unsigned n, const double a[n]) {
  if (n == 0 || !a) return 0.0;
  double norm = 0.0;
  for (unsigned i = 0; i < n; i++) norm += a[i] * a[i];
  return sqrt(norm);
}

double compute_matrix_trace(unsigned n, const double A[n][n]) {
  if (n == 0 || !A) return 0.0;
  double trace = 0.0;
  for (unsigned i = 0; i < n; i++) trace += A[i][i];
  return trace;
}

double calculate_determinant(unsigned n, const double A[n][n]) {
  double M[n][n];
  for (unsigned i = 0; i < n; i++)
    for (unsigned j = 0; j < n; j++)
      M[i][j] = A[i][j];

  double det = 1;
  for (unsigned i = 0; i < n; i++) {
    unsigned pivot = i;
    for (unsigned r = i + 1; r < n; r++)
      if (fabs(M[r][i]) > fabs(M[pivot][i]))
        pivot = r;
    if (fabs(M[pivot][i]) < 1e-12) return 0;

    if (pivot != i) {
      for (unsigned c = i; c < n; c++) {
        double t = M[i][c];
        M[i][c] = M[pivot][c];
        M[pivot][c] = t;
      }
      det = -det;
    }

    det *= M[i][i];
    for (unsigned r = i + 1; r < n; r++) {
      double factor = M[r][i] / M[i][i];
      for (unsigned c = i + 1; c < n; c++) M[r][c] -= factor * M[i][c];
    }
  }
  return det;
}

[[nodiscard]] double **allocate_zero_matrix(unsigned m, unsigned n) {
  double **matrix = malloc(m * sizeof(double *));
  if (!matrix) return nullptr;
  for (unsigned u = 0; u < m; u++) {
    matrix[u] = calloc(n, sizeof(double));
    if (!matrix[u]) {
      for (unsigned v = 0; v < u; v++) free(matrix[v]);
      free(matrix);
      return nullptr;
    }
  }
  return matrix;
}



void delete_graph(Graph *g) {
  if (!g) return;
  if (g->edges)
    for (unsigned v = 0; v < g->size; v++) {
      Edge *e = g->edges[v];
      while (e) {
        Edge *next = e->next;
        free(e);
        e = next;
      }
    }
  free(g->edges);
  free(g);
}

void addVertex(Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return;
  Edge **edges = realloc(g->edges, (g->size + 1) * sizeof(Edge *));
  if (!edges) return;
  g->edges = edges;
  g->edges[g->size] = nullptr;
  g->size = g->size + 1;
}

void deleteSelfLoops(Graph *g) {
  if (!g) return;
  for (unsigned v = 0; v < g->size; v++)
    delete_matching_directed_edges(g, v, v);
}

void deleteInvalidEdges(Graph *g) {
  if (!g || !g->edges) return;
  for (unsigned v = 0; v < g->size; v++) {
    Edge **e = &g->edges[v];
    while (*e)
      if ((*e)->destination >= g->size) {
        Edge *next = (*e)->next;
        free(*e);
        *e = next;
      } else {
        e = &(*e)->next;
      }
  }
}

void printGraph(const Graph *g) {
  printf("{\n");
  if (!g || g->size == 0 || !g->edges) return;
  for (unsigned v = 0; v < g->size; v++)
    if (g->edges[v]) {
      printf("  ");
      for (Edge *e = g->edges[v]; e; e = e->next) printf("(%u, %u, %lg), ", v, e->destination, e->weight);
      printf("\n");
    }
  printf("}\n");
}

void deleteDirectedEdgeByIndex(Graph *g, unsigned i) {
  if (!g || !g->edges) return;
  unsigned j = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge **e = &g->edges[v]; *e; e = &(*e)->next) {
      if (j == i) {
        Edge *edge = *e;
        *e = edge->next;
        free(edge);
        return;
      }
      j++;
    }
}

void deleteOutgoingEdges(Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return;
  Edge *e = g->edges[v];
  while (e) {
    Edge *next = e->next;
    free(e);
    e = next;
  }
  g->edges[v] = nullptr;
}

void deleteIncomingEdges(Graph *g, unsigned v) {
  if (!g) return;
  for (unsigned u = 0; u < g->size; u++)
    delete_matching_directed_edges(g, u, v);
}

void deleteVertex(Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return;
  deleteIncomingEdges(g, v);
  deleteOutgoingEdges(g, v);
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination > v)
        e->destination--;
  for (unsigned u = v + 1; u < g->size; u++)
    g->edges[u - 1] = g->edges[u];
  g->size--;
}

void add_directed_edge(Graph *g, unsigned u, unsigned v) {
  add_weighted_directed_edge(g, u, v, 1);
}

void add_undirected_edge(Graph *g, unsigned u, unsigned v) {
  add_weighted_undirected_edge(g, u, v, 1);
}

void delete_first_directed_edge(Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size) return;
  Edge **e = &g->edges[u];
  while (*e) {
    Edge *current = *e;
    if (current->destination == v) {
      *e = current->next;
      free(current);
      return;
    }
    e = &current->next;
  }
}

void delete_first_undirected_edge(Graph *g, unsigned u, unsigned v) {
  delete_first_directed_edge(g, u, v);
  delete_first_directed_edge(g, v, u);
}

void delete_matching_directed_edges(Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return;
  Edge **e = &g->edges[u];
  while (*e)
    if ((*e)->destination == v) {
      Edge *temporary = *e;
      *e = (*e)->next;
      free(temporary);
    } else {
      e = &(*e)->next;
    }
}

void delete_matching_undirected_edges(Graph *g, unsigned u, unsigned v) {
  delete_matching_directed_edges(g, u, v);
  delete_matching_directed_edges(g, v, u);
}

void transfer_outgoing_edges(Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size || u == v) return;
  while (g->edges[v]) {
    Edge *e = g->edges[v];
    g->edges[v] = e->next;
    e->next = g->edges[u];
    g->edges[u] = e;
  }
}

void transfer_incoming_edges(Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return;
  for (unsigned w = 0; w < g->size; w++)
    for (Edge *e = g->edges[w]; e; e = e->next)
      if (e->destination == v)
        e->destination = u;
}

void transfer_undirected_edges(Graph *g, unsigned u, unsigned v) {
  transfer_outgoing_edges(g, u, v);
  transfer_incoming_edges(g, u, v);
}

void contract_vertices(Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size || u == v) return;
  delete_matching_undirected_edges(g, v, u);
  transfer_undirected_edges(g, u, v);
  for (unsigned w = v + 1; w < g->size; w++) g->edges[w - 1] = g->edges[w];
  g->size--;
  for (unsigned w = 0; w < g->size; w++)
    for (Edge *e = g->edges[w]; e; e = e->next)
      if (e->destination > v)
        e->destination--;
}

void subdivideEdge(Graph *g, unsigned u, unsigned v) {
  if (!g) return;
  double weight = get_first_edge_weight(g, u, v);
  delete_first_weighted_directed_edge(g, u, v, weight);
  addVertex(g);
  add_weighted_directed_edge(g, u, g->size - 1, weight / 2);
  add_weighted_directed_edge(g, g->size - 1, v, weight / 2);
}

void add_weighted_directed_edge(Graph *g, unsigned u, unsigned v, double weight) {
  if (!g || !g->edges || u >= g->size || v >= g->size || isnan(weight)) return;
  Edge *e = malloc(sizeof(Edge));
  if (!e) return;
  e->destination = v;
  e->weight = weight;
  e->next = g->edges[u];
  g->edges[u] = e;
}

void add_weighted_undirected_edge(Graph *g, unsigned u, unsigned v, double weight) {
  add_weighted_directed_edge(g, u, v, weight);
  add_weighted_directed_edge(g, v, u, weight);
}

void delete_first_weighted_directed_edge(Graph *g, unsigned u, unsigned v, double weight) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return;
  Edge **e = &g->edges[u];
  while (*e)
    if ((*e)->destination == v && (*e)->weight == weight) {
      Edge *temporary = *e;
      *e = (*e)->next;
      free(temporary);
      break;
    } else {
      e = &(*e)->next;
    }
}

void delete_first_weighted_undirected_edge(Graph *g, unsigned u, unsigned v, double weight) {
  delete_first_weighted_directed_edge(g, u, v, weight);
  delete_first_weighted_directed_edge(g, v, u, weight);
}

void delete_matching_weighted_directed_edges(Graph *g, unsigned u, unsigned v, double weight) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return;
  Edge **e = &g->edges[u];
  while (*e)
    if ((*e)->destination == v && (*e)->weight == weight) {
      Edge *temporary = *e;
      *e = (*e)->next;
      free(temporary);
    } else {
      e = &(*e)->next;
    }
}

void delete_matching_weighted_undirected_edges(Graph *g, unsigned u, unsigned v, double weight) {
  delete_matching_weighted_directed_edges(g, u, v, weight);
  delete_matching_weighted_directed_edges(g, v, u, weight);
}

void fill_weighted_adjacency_matrix(const Graph *g, unsigned n, double A[n][n]) {
  if (!is_valid(g) || !A) return;

  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++)
      A[u][v] = 0.0;

  for (unsigned u = 0; u < n && u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < n)
        A[u][e->destination] += e->weight;
}

void fill_laplacian_matrix(const Graph *g, unsigned n, double L[n][n]) {
  if (!is_valid(g) || !L) return;

  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++)
      L[u][v] = 0.0;

  for (unsigned u = 0; u < n && u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < n) {
        L[u][u] += e->weight;
        L[u][e->destination] -= e->weight;
      }
}

void fill_signless_laplacian_matrix(const Graph *g, unsigned n, double Q[n][n]) {
  for (unsigned i = 0; i < n; i++)
    for (unsigned j = 0; j < n; j++)
      Q[i][j] = 0.0;

  if (!is_valid(g) || !is_undirected(g) || g->size != n) return;

  for (unsigned u = 0; u < n; u++)
    for (const Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination != u) {
        double w = e->weight;
        Q[u][u] += w;
        Q[u][e->destination] += w;
      }
}

void fill_normalized_laplacian_matrix(const Graph *g, unsigned n, double L[n][n]) {
  for (unsigned i = 0; i < n; i++)
    for (unsigned j = 0; j < n; j++)
      L[i][j] = 0.0;

  if (!is_valid(g) || !is_undirected(g) || g->size != n) return;

  double deg[n];
  for (unsigned u = 0; u < n; u++) {
    deg[u] = 0.0;
    for (const Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination != u)
        deg[u] += e->weight;
    if (deg[u] > 0.0) L[u][u] = 1.0;
  }

  for (unsigned u = 0; u < n; u++)
    if (deg[u] > 0.0)
      for (const Edge *e = g->edges[u]; e; e = e->next) {
        unsigned v = e->destination;
        if (v != u && deg[v] > 0.0)
          L[u][v] -= e->weight / sqrt(deg[u] * deg[v]);
      }
}

void fill_shifted_laplacian_matrix(const Graph *g, unsigned n, double M[n][n]) {
  if (!is_valid(g) || !M || n == 0) return;

  fill_laplacian_matrix(g, n, M);
  double shift = 1.0 / (double)n;
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++)
      M[u][v] += shift;
}



bool is_valid(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination >= g->size)
        return false;
  return true;
}

bool is_empty(const Graph *g) {
  return g && g->size == 0;
}

bool is_trivial(const Graph *g) {
  return g && g->size == 1 && is_edgeless(g);
}

bool is_edgeless(const Graph *g) {
  return count_directed_edges(g) == 0;
}

bool is_regular(const Graph *g) {
  return is_k_regular(g, get_out_degree(g, 0));
}

bool isComplete(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  bool visited[g->size];
  for (unsigned u = 0; u < g->size; u++) {
    for (unsigned v = 0; v < g->size; v++) visited[v] = false;
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size)
        visited[e->destination] = true;
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && !visited[v])
        return false;
  }
  return true;
}

bool has_self_loops(const Graph *g) {
  return countSelfLoops(g) > 0;
}

bool is_balanced(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  int balance[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        balance[v]++;
        balance[e->destination]--;
      }
  for (unsigned v = 0; v < g->size; v++)
    if (balance[v] != 0)
      return false;
  return true;
}

bool is_eulerian_directed(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return false;
  unsigned start = UINT_MAX;
  for (unsigned u = 0; u < g->size; u++) {
    unsigned out = get_out_degree(g, u);
    if (out != getInDegree(g, u)) return false;
    if (out > 0 && start == UINT_MAX) start = u;
  }
  if (start == UINT_MAX) return g->size == 1;
  bool *reachable = getVerticesReachableFrom(g, start);
  if (!reachable) return false;
  bool ok = true;
  for (unsigned u = 0; u < g->size; u++)
    if (get_out_degree(g, u) > 0 && !reachable[u]) {
      ok = false;
      break;
    }
  free(reachable);
  return ok;
}

bool is_eulerian_undirected(const Graph *g) {
  if (!is_valid(g) || g->size == 0 || !is_undirected(g)) return false;

  unsigned start = UINT_MAX;
  for (unsigned u = 0; u < g->size; u++) {
    unsigned deg = get_out_degree(g, u);
    // An undirected self-loop is stored as either 1 or 2 (u, u) edges;
    // each undirected self-loop contributes 2 to vertex degree.
    if (countSelfLoopsAtVertex(g, u) % 2 == 1) deg += 1;
    if (deg % 2 != 0) return false;
    if (deg > 0 && start == UINT_MAX) start = u;
  }

  // An edgeless graph is connected (and thus trivially Eulerian) iff it has 1 vertex.
  if (start == UINT_MAX) return g->size == 1;

  bool *reachable = getVerticesReachableFrom(g, start);
  if (!reachable) return false;

  bool ok = true;
  for (unsigned u = 0; u < g->size; u++)
    if (g->edges[u] && !reachable[u]) {
      ok = false;
      break;
    }

  free(reachable);
  return ok;
}

bool is_eulerian_trail_graph(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return false;
  if (count_directed_edges(g) == 0) return g->size == 1;

  unsigned length = 0;
  unsigned *trail = find_eulerian_path_or_circuit(g, &length);
  free(trail);
  return trail != nullptr;
}

bool is_weakly_connected(const Graph *g) {
  return count_weakly_connected_components(g) <= 1;
}

bool is_strongly_connected(const Graph *g) {
  return count_strongly_connected_components(g) <= 1;
}

bool is_connected(const Graph *g) {
  return count_components(g) <= 1;
}

bool is_bipartite(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  unsigned colors[g->size] = {}, stack[g->size];
  for (unsigned u = 0; u < g->size; u++) {
    if (colors[u] != 0) continue;
    unsigned top = 0;
    stack[top++] = u;
    colors[u] = 1;
    while (top > 0) {
      unsigned v = stack[--top], c = 3 - colors[v];
      for (Edge *e = g->edges[v]; e; e = e->next) {
        if (e->destination >= g->size) continue;
        if (colors[e->destination] == 0) {
          colors[e->destination] = c;
          stack[top++] = e->destination;
        } else if (colors[e->destination] == colors[v]) {
          return false;
        }
      }
    }
  }
  return true;
}

bool is_cubic_bipartite(const Graph *g) {
  return is_cubic(g) && is_bipartite(g);
}

bool is_undirected(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next) {
      if (v == e->destination) {
        if (count_matching_weighted_edges(g, v, e->destination, e->weight) % 2 != 0)
          return false;
      } else {
        if (count_matching_weighted_edges(g, v, e->destination, e->weight) != count_matching_weighted_edges(g, e->destination, v, e->weight))
          return false;
      }
    }
  return true;
}

bool has_parallel_edges(const Graph *g) {
  return count_parallel_edges(g) > 0;
}

bool is_directed_forest(const Graph *g) {
  if (!is_valid(g) || has_directed_cycle(g)) return false;
  for (unsigned v = 0; v < g->size; v++)
    if (getInDegree(g, v) > 1)
      return false;
  return true;
}

bool is_undirected_forest(const Graph *g) {
  return is_undirected(g) && !has_self_loops(g) && count_undirected_edges(g) == g->size - count_components(g);
}

bool is_directed_tree(const Graph *g) {
  return g && g->size > 0 && is_directed_forest(g) && count_sources(g) == 1;
}

bool is_undirected_tree(const Graph *g) {
  return is_valid(g) && g->size > 0 && is_weakly_connected(g) &&
    is_undirected(g) && !has_self_loops(g) && count_undirected_edges(g) == g->size - 1;
}

bool is_directed_path_graph(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  unsigned start = g->size, zero = 0, in[g->size] = {};
  for (unsigned v = 0; v < g->size; v++) {
    unsigned out = 0;
    for (Edge *e = g->edges[v]; e; e = e->next) {
      if (e->destination >= g->size) return false;
      in[e->destination]++;
      out++;
    }
    if (out > 1) return false;
    if (out == 0) zero++;
  }
  for (unsigned v = 0; v < g->size; v++) {
    if (in[v] > 1) return false;
    if (in[v] == 0) start = v;
  }
  if (start == g->size || zero != 1) return false;
  unsigned current = start, count = 0;
  while (current != g->size) {
    count++;
    unsigned next = g->size;
    for (Edge *e = g->edges[current]; e; e = e->next) next = e->destination;
    current = next;
  }
  return count == g->size;
}

bool is_undirected_path_graph(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  unsigned start = g->size, total = 0;
  for (unsigned v = 0; v < g->size; v++) {
    unsigned degree = 0;
    for (Edge *e = g->edges[v]; e; e = e->next) {
      if (e->destination >= g->size) return false;
      degree++;
    }
    if (degree > 2) return false;
    if (degree <= 1) start = v;
    total += degree;
  }
  if (start == g->size || total != 2 * (g->size - 1)) return false;
  unsigned current = start, previous = g->size, count = 0;
  while (current != g->size) {
    count++;
    unsigned next = g->size;
    for (Edge *e = g->edges[current]; e; e = e->next)
      if (e->destination != previous)
        next = e->destination;
    previous = current;
    current = next;
  }
  return count == g->size;
}

bool isCycleGraph(const Graph *g) {
  return getSize(g) >= 3 && !has_self_loops(g) && !has_parallel_edges(g) && is_undirected(g) && is_weakly_connected(g) && is_k_regular(g, 2);
}

bool isStarGraph(const Graph *g) {
  if (!g || g->size < 2 || !is_undirected(g)) return false;
  unsigned count = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (get_out_degree(g, v) == g->size - 1)
      count++;
    else if (get_out_degree(g, v) != 1)
      return false;
  return (g->size == 2 && count == 2) || (g->size > 2 && count == 1);
}

bool is_wheel_graph(const Graph *g) {
  if (!is_valid(g) || g->size < 4 || !is_undirected(g)) return false;
  unsigned hub = UINT_MAX;
  unsigned hubCount = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (get_out_degree(g, v) == g->size - 1) {
      hub = v;
      hubCount++;
    } else if (get_out_degree(g, v) != 3) {
      return false;
    }
  if ((g->size == 4 && hubCount != 4) || (g->size > 4 && hubCount != 1)) return false;
  unsigned visitedCount = 0;
  unsigned previous = hub;
  unsigned current = hub;
  do {
    visitedCount++;
    unsigned next = UINT_MAX;
    for (Edge *e = g->edges[current]; e && next == UINT_MAX; e = e->next)
      if (e->destination != hub && e->destination != previous)
        next = e->destination;
    previous = current;
    current = next;
  } while (current != UINT_MAX);
  return visitedCount == g->size;
}

bool has_isolated_vertices(const Graph *g) {
  return count_isolated_vertices(g) > 0;
}

bool is_tournament(const Graph *g) {
  if (!is_valid(g)) return false;
  if (g->size == 0) return true;
  unsigned adj[g->size][g->size] = {};
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      adj[u][e->destination]++;
  for (unsigned u = 0; u < g->size; u++) {
    if (adj[u][u] != 0)
      return false;
    for (unsigned v = u + 1; v < g->size; v++)
      if (adj[u][v] + adj[v][u] != 1)
        return false;
  }
  return true;
}

bool has_negative_weights(const Graph *g) {
  if (!g || !g->edges) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->weight < 0)
        return true;
  return false;
}

bool has_infinite_weights(const Graph *g) {
  if (!g || !g->edges) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->weight == INFINITY)
        return true;
  return false;
}

bool is_cubic(const Graph *g) {
  return is_k_regular(g, 3);
}

bool has_directed_cycle(const Graph *g) {
  if (!is_valid(g)) return false;
  unsigned *order = get_topological_sort(g);
  free(order);
  return !order;
}

bool has_undirected_cycle(const Graph *g) {
  return is_undirected(g) && !is_undirected_forest(g);
}

bool has_negative_cycle(const Graph *g) {
  if (!is_valid(g)) return false;
  double distances[g->size] = {};
  for (unsigned i = 1; i < g->size; i++)
    for (unsigned v = 0; v < g->size; v++)
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (distances[v] + e->weight < distances[e->destination])
          distances[e->destination] = distances[v] + e->weight;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (distances[v] + e->weight < distances[e->destination])
        return true;
  return false;
}

static bool has_path_of_length(const Graph *g, unsigned current, unsigned target, unsigned k, bool *visited) {
  if (k == 0) return current == target;
  if (current == target) return false;
  visited[current] = true;
  for (Edge *e = g->edges[current]; e; e = e->next) {
    unsigned next = e->destination;
    if (!visited[next])
      if (has_path_of_length(g, next, target, k - 1, visited)) {
        visited[current] = false;
        return true;
      }
  }
  visited[current] = false;
  return false;
}

bool is_pancyclic(const Graph *g) {
  if (!is_valid(g) || g->size < 3) return false;
  bool visited[g->size] = {};
  for (unsigned k = 3; k <= g->size; k++) {
    bool found = false;
    for (unsigned u = 0; u < g->size && !found; u++)
      for (unsigned v = 0; v < g->size && !found; v++)
        if (u != v && has_directed_edge(g, v, u) && has_path_of_length(g, u, v, k - 1, visited))
          found = true;
    if (!found) return false;
  }
  return true;
}

bool is_self_complementary(const Graph *g) {
  if (!g) return false;
  Graph *complement = create_complement(g);
  if (!complement) return false;
  bool result = is_isomorphic(g, complement);
  delete_graph(complement);
  return result;
}

bool is_chordal(const Graph *g) {
  if (!g) return false;
  Graph *copy = copy_graph(g);
  if (!copy) return false;
  while (copy->size > 0) {
    unsigned v = 0;
    while (v < copy->size && !is_simplicial(copy, v)) v++;
    if (v == copy->size) {
      delete_graph(copy);
      return false;
    }
    deleteVertex(copy, v);
  }
  delete_graph(copy);
  return true;
}

bool is_strongly_chordal(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g)) return false;
  Graph *copy = copy_graph(g);
  if (!copy) return false;
  while (copy->size > 0) {
    unsigned v = 0;
    while (v < copy->size && !is_simple_vertex(copy, v)) v++;
    if (v == copy->size) {
      delete_graph(copy);
      return false;
    }
    deleteVertex(copy, v);
  }
  delete_graph(copy);
  return true;
}

bool is_chordal_bipartite(const Graph *g) {
  if (!is_bipartite(g)) return false;

  for (unsigned k = 6; k <= g->size; k += 2) {
    Graph *cycle = create_cycle_graph(k);
    if (!cycle) return false;
    bool has_long_hole = has_induced_subgraph(cycle, g);
    delete_graph(cycle);
    if (has_long_hole) return false;
  }

  return true;
}

bool is_perfect(const Graph *g) {
  if (!is_valid(g)) return false;
  if (g->size == 0) return true;
  bool subset[g->size] = {};
  while (next_subset(g->size, subset)) {
    Graph *subgraph = create_induced_subgraph(g, subset);
    if (!subgraph) return false;
    bool equal = calculate_chromatic_number(subgraph) == calculate_clique_number(subgraph);
    delete_graph(subgraph);
    if (!equal) return false;
  }
  return true;
}

static bool has_k33_minor_rec(const Graph *g, unsigned v, unsigned part[g->size]) {
  if (v == g->size) return is_k33_partition(g, part);
  for (unsigned c = 0; c <= 6; c++) {
    part[v] = c;
    if (has_k33_minor_rec(g, v + 1, part)) return true;
  }
  return false;
}

static bool has_clique_minor_rec(const Graph *g, unsigned k, unsigned v, unsigned max_used, unsigned part[g->size]) {
  if (v == g->size)
    return max_used + 1 == k && is_hadwiger_partition(g, part);
  unsigned limit = max_used + 1 < k ? max_used + 1 : k - 1;
  for (unsigned c = 0; c <= limit; c++) {
    part[v] = c;
    if (has_clique_minor_rec(g, k, v + 1, c > max_used ? c : max_used, part)) return true;
  }
  return false;
}

bool is_planar(const Graph *g) {
  if (!is_valid(g)) return false;
  if (g->size < 5) return true;

  Graph *u = createUnderlying(g);
  if (!u) return false;

  unsigned part[u->size];
  part[0] = 0;
  bool has_k5 = has_clique_minor_rec(u, 5, 1, 0, part);
  bool has_k33 = !has_k5 && u->size >= 6 && has_k33_minor_rec(u, 0, part);

  delete_graph(u);
  return !has_k5 && !has_k33;
}

bool is_outerplanar(const Graph *g) {
  if (!g) return false;
  if (g->size <= 3) return true;
  if (!g->edges) return false;
  bool adjacent[g->size][g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        adjacent[v][e->destination] = true;
        adjacent[e->destination][v] = true;
      }
  bool progress, removed[g->size] = {};
  do {
    progress = false;
    for (unsigned u = 0; u < g->size; u++) {
      if (removed[u]) continue;
      unsigned degree = 0, neighbors[2];
      for (unsigned v = 0; v < g->size; v++)
        if (!removed[v] && adjacent[u][v] && u != v) {
          if (degree < 2) neighbors[degree] = v;
          degree++;
        }
      if (degree == 2) {
        adjacent[neighbors[0]][neighbors[1]] = true;
        adjacent[neighbors[1]][neighbors[0]] = true;
      }
      if (degree <= 2) {
        removed[u] = true;
        progress = true;
      }
    }
  } while (progress);
  for (unsigned v = 0; v < g->size; v++)
    if (!removed[v])
      return false;
  return true;
}

bool is_maximal_planar(const Graph *g) {
  if (!is_simple_undirected(g)) return false;
  if (g->size <= 2) return isComplete(g);
  return is_planar(g) && count_undirected_edges(g) == 3 * g->size - 6;
}

bool is_maximal_outerplanar(const Graph *g) {
  if (!is_simple_undirected(g)) return false;
  if (g->size <= 1) return true;
  return is_outerplanar(g) && count_undirected_edges(g) == 2 * g->size - 3;
}

bool is_self_centered(const Graph *g) {
  if (!g) return false;
  if (g->size <= 1) return true;
  double radius = calculateWeightedRadius(g);
  return radius < INFINITY && radius == calculateWeightedDiameter(g);
}

bool is_distance_regular(const Graph *g) {
  if (!g || g->size == 0 || !g->edges || has_self_loops(g) || has_parallel_edges(g)) return false;
  unsigned **distance = calculate_all_pairs_unweighted_distances(g);
  if (!distance) return false;
  unsigned diameter = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++) {
      if (distance[u][v] == UINT_MAX || distance[u][v] != distance[v][u]) {
        for (unsigned w = 0; w < g->size; w++) free(distance[w]);
        free(distance);
        return false;
      }
      if (distance[u][v] > diameter) diameter = distance[u][v];
    }
  unsigned b_parameter[diameter + 1];
  unsigned c_parameter[diameter + 1];
  bool seen[diameter + 1] = {};
  bool regular = true;
  for (unsigned u = 0; u < g->size && regular; u++)
    for (unsigned v = 0; v < g->size && regular; v++) {
      unsigned count_b = 0, count_c = 0;
      for (Edge *e = g->edges[v]; e; e = e->next) {
        if (distance[u][e->destination] == distance[u][v] + 1) count_b++;
        else if (distance[u][v] > 0 && distance[u][e->destination] == distance[u][v] - 1) count_c++;
      }
      if (!seen[distance[u][v]]) {
        b_parameter[distance[u][v]] = count_b;
        c_parameter[distance[u][v]] = count_c;
        seen[distance[u][v]] = true;
      } else if (b_parameter[distance[u][v]] != count_b || c_parameter[distance[u][v]] != count_c) {
        regular = false;
      }
    }
  for (unsigned u = 0; u < g->size; u++) free(distance[u]);
  free(distance);
  return regular;
}

bool has_hamiltonian_path(const Graph *g) {
  if (!is_valid(g)) return false;
  if (g->size == 0) return true;
  unsigned p[g->size];
  for (unsigned v = 0; v < g->size; v++) p[v] = v;
  do {
    if (isHamiltonianPath(g, p, g->size)) return true;
  } while (next_permutation(g->size, p));
  return false;
}

bool hasHamiltonianPathSufficientCondition(const Graph *g) {
  if (!g) return false;
  if (g->size < 2) return true;
  if (!g->edges) return false;
  unsigned n = g->size, degree[n] = {};
  bool adjacent[n][n];
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++)
      adjacent[u][v] = (u == v);
  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && !adjacent[u][e->destination]) {
        adjacent[u][e->destination] = true;
        degree[u]++;
      }
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = u + 1; v < n; v++)
      if (!adjacent[u][v] && degree[u] + degree[v] < n - 1)
        return false;
  return true;
}

bool has_hamiltonian_cycle(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return false;
  unsigned cycle[g->size + 1];
  for (unsigned v = 0; v < g->size; v++) cycle[v] = v;
  do {
    cycle[g->size] = cycle[0];
    if (is_hamiltonian_cycle(g, cycle, g->size + 1)) return true;
  } while (next_permutation(g->size - 1, cycle + 1));
  return false;
}

bool is_traceable(const Graph *g) {
  return has_hamiltonian_path(g);
}

bool is_hamiltonian(const Graph *g) {
  return has_hamiltonian_cycle(g);
}

bool is_permutation_graph(const Graph *g) {
  if (!g || g->size < 4) return true;
  bool grid[g->size][g->size];
  for (unsigned phase = 0; phase < 2; phase++) {
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        grid[u][v] = u != v && has_directed_edge(g, u, v) ^ phase;
    for (bool dirty = true; dirty; ) {
      dirty = false;
      for (unsigned u = 0; u < g->size; u++)
        for (unsigned v = 0; v < g->size; v++)
          if (grid[u][v])
            for (unsigned w = 0; w < g->size; w++)
              if (u != w && v != w && grid[v][w] && !grid[u][w]) {
                if (grid[w][u]) return false;
                grid[u][w] = dirty = true;
                grid[w][v] = grid[v][u] = false;
              }
    }
  }
  return true;
}

bool is_interval_graph(const Graph *g) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!g->edges) return false;
  unsigned p[g->size];
  for (unsigned v = 0; v < g->size; v++) p[v] = v;
  do {
    bool valid = true;
    for (unsigned i = 0; i < g->size && valid; i++)
      for (unsigned j = i + 1; j < g->size && valid; j++)
        for (unsigned k = j + 1; k < g->size && valid; k++)
          if (
            (has_directed_edge(g, p[i], p[k]) || has_directed_edge(g, p[k], p[i])) &&
            !has_directed_edge(g, p[i], p[j]) && !has_directed_edge(g, p[j], p[i]))
              valid = false;
    if (valid) return true;
  } while (next_permutation(g->size, p));
  return false;
}

bool has_sources(const Graph *g) {
  return find_source(g) != UINT_MAX;
}

bool has_sinks(const Graph *g) {
  return find_sink(g) != UINT_MAX;
}

bool is_panconnected(const Graph *g) {
  if (!g || g->size < 2 || !g->edges) return false;
  bool *visited = calloc(g->size, sizeof(bool));
  if (!visited) return false;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v)
        for (unsigned k = 1; k < g->size; k++)
          if (!has_path_of_length(g, u, v, k, visited)) {
            free(visited);
            return false;
          }
  free(visited);
  return true;
}

bool is_cactus(const Graph *g) {
  if (!is_simple_undirected(g) || !is_weakly_connected(g)) return false;
  return count_simple_cycles(g) == count_undirected_edges(g) + 1 - g->size;
}

bool is_split_graph(const Graph *g) {
  if (!is_simple_undirected(g)) return false;
  unsigned n = g->size;
  if (n <= 2) return true;

  unsigned *d = get_out_degrees(g);
  if (!d) return false;
  sort_unsigned_descending(n, d);

  unsigned m = 0;
  while (m < n && d[m] >= m) m++;

  unsigned left_sum = 0, right_sum = 0;
  for (unsigned i = 0; i < m; i++) left_sum += d[i];
  for (unsigned i = m; i < n; i++) right_sum += d[i];

  free(d);
  return left_sum == m * (m - 1) + right_sum;
}

bool is_cograph(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g)) return false;
  Graph *p4 = create_undirected_path(4);
  if (!p4) return false;
  bool found = has_induced_subgraph(p4, g);
  delete_graph(p4);
  return !found;
}

static bool orient_and_propagate(unsigned n, bool adj[n][n], int dir[n][n], unsigned u, unsigned v) {
  dir[u][v] = 1;
  dir[v][u] = -1;

  // Propagate forced orientations along induced P3s:
  // If u -> v and v - w with no edge u - w, then v -> w is forced (otherwise u -> v <- w violates transitivity).
  for (unsigned w = 0; w < n; w++) {
    if (w == u || w == v) continue;
    if (adj[v][w] && !adj[u][w]) {
      if (dir[v][w] == -1) return false;
      if (dir[v][w] == 0 && !orient_and_propagate(n, adj, dir, v, w)) return false;
    }
    if (adj[u][w] && !adj[v][w]) {
      if (dir[w][u] == -1) return false;
      if (dir[w][u] == 0 && !orient_and_propagate(n, adj, dir, w, u)) return false;
    }
  }
  return true;
}

bool is_comparability_graph(const Graph *g) {
  if (!is_simple_undirected(g)) return false;
  unsigned n = g->size;
  if (n <= 2) return true;

  bool adj[n][n] = {};
  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < n)
        adj[u][e->destination] = true;

  // dir[u][v] == 1 means u -> v, -1 means v -> u, 0 means unoriented
  int dir[n][n] = {};

  for (unsigned u = 0; u < n; u++)
    for (unsigned v = u + 1; v < n; v++)
      if (adj[u][v] && dir[u][v] == 0)
        if (!orient_and_propagate(n, adj, dir, u, v))
          return false;

  // Verify the resulting orientation is strictly transitive (if u -> v and v -> w, then u -> w)
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++)
      if (dir[u][v] == 1)
        for (unsigned w = 0; w < n; w++)
          if (dir[v][w] == 1 && dir[u][w] != 1)
            return false;

  return true;
}

bool is_threshold_graph(const Graph *g) {
  if (!is_simple_undirected(g)) return false;
  unsigned n = g->size;
  if (n <= 1) return true;

  bool removed[n] = {};
  unsigned remaining = n;

  while (remaining > 1) {
    bool found = false;
    for (unsigned v = 0; v < n; v++) {
      if (removed[v]) continue;
      unsigned deg = 0;
      for (unsigned u = 0; u < n; u++)
        if (u != v && !removed[u] && has_directed_edge(g, v, u))
          deg++;
      if (deg == 0 || deg == remaining - 1) {
        removed[v] = true;
        remaining--;
        found = true;
        break;
      }
    }
    if (!found) return false;
  }
  return true;
}

bool is_strongly_regular(const Graph *g) {
  if (!is_simple_undirected(g)) return false;
  unsigned n = g->size;
  if (n < 3) return false;

  unsigned min_deg = get_minimum_degree(g);
  unsigned max_deg = get_maximum_degree(g);
  unsigned k = min_deg / 2;
  if (min_deg != max_deg || k == 0 || k >= n - 1) return false;

  unsigned lambda = UINT_MAX;
  unsigned mu = UINT_MAX;

  for (unsigned u = 0; u < n; u++)
    for (unsigned v = u + 1; v < n; v++) {
      unsigned common = count_common_neighbors(g, u, v);
      unsigned *expected = has_directed_edge(g, u, v) ? &lambda : &mu;
      if (*expected == UINT_MAX) *expected = common;
      else if (*expected != common) return false;
    }

  return true;
}

bool is_claw_free(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g)) return false;
  Graph *claw = create_star_graph(4);
  if (!claw) return false;
  bool found = has_induced_subgraph(claw, g);
  delete_graph(claw);
  return !found;
}

bool is_biconnected(const Graph *g) {
  return is_valid(g) && is_undirected(g) && is_k_connected(g, 2);
}

bool is_bridge_free(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g))
    return false;

  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u < e->destination && is_undirected_bridge(g, u, e->destination))
        return false;

  return true;
}

bool is_dag(const Graph *g) {
  return is_valid(g) && !has_directed_cycle(g);
}

bool is_line_graph(const Graph *g) {
  if (!is_simple_undirected(g)) return false;
  if (g->size <= 3) return true;

  // Beineke's 9 forbidden induced subgraphs:
  // { num_vertices, num_edges, { u0, v0, u1, v1, ... } }
  static const struct {
    unsigned n;
    unsigned m;
    unsigned edges[20];
  } forbidden[9] = {
    // 1. K_{1,3} (claw)
    { 4, 3, { 0,1, 0,2, 0,3 } },
    // 2. K_5 - e
    { 5, 9, { 0,1, 0,2, 0,3, 0,4, 1,2, 1,3, 1,4, 2,3, 2,4 } },
    // 3. K_{1,1,3} (two adjacent hubs connected to 3 independent vertices)
    { 5, 7, { 0,1, 0,2, 0,3, 0,4, 1,2, 1,3, 1,4 } },
    // 4. Diamond + pendant on a degree-2 vertex
    { 5, 6, { 0,1, 0,2, 0,3, 1,2, 1,3, 2,4 } },
    // 5. Triangle with 2 leaves on one vertex and 1 leaf on another
    { 6, 7, { 0,1, 1,2, 2,0, 0,3, 0,4, 1,5 } },
    // 6. K_4 - e with a leaf on each degree-3 vertex
    { 6, 7, { 0,1, 0,2, 0,3, 1,2, 1,3, 0,4, 1,5 } },
    // 7. 2-fan + pendant (K_4 - e dominated by vertex 4, plus leaf 5 on vertex 0)
    { 6, 9, { 0,1, 0,2, 0,3, 1,2, 1,3, 0,4, 1,4, 2,4, 3,4 } },
    // 8. 3-prism minus one prism edge (or 4-wheel with 2 leaves / pyramid variant)
    { 6, 8, { 0,1, 1,2, 2,0, 3,4, 4,5, 5,3, 0,3, 1,4 } },
    // 9. W_5 (5-wheel)
    { 6, 10, { 0,1, 0,2, 0,3, 0,4, 0,5, 1,2, 2,3, 3,4, 4,5, 5,1 } }
  };

  for (unsigned i = 0; i < 9; i++) {
    Graph *f = create_graph(forbidden[i].n);
    if (!f) return false;
    for (unsigned e = 0; e < forbidden[i].m; e++)
      add_undirected_edge(f, forbidden[i].edges[2 * e], forbidden[i].edges[2 * e + 1]);

    bool found = has_induced_subgraph(f, g);
    delete_graph(f);
    if (found) return false;
  }

  return true;
}

bool is_series_parallel(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g)) return false;

  unsigned n = g->size;
  if (n <= 3) return true;

  unsigned mult[n][n] = {};
  unsigned deg[n] = {};
  bool active[n];
  for (unsigned i = 0; i < n; i++) active[i] = true;

  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u < e->destination) {
        mult[u][e->destination]++;
        mult[e->destination][u]++;
        deg[u]++;
        deg[e->destination]++;
      }

  unsigned remaining = n;
  bool changed = true;
  while (changed && remaining > 0) {
    changed = false;

    // 1. Parallel reduction: merge parallel edges between u and v into a single edge
    for (unsigned u = 0; u < n; u++) {
      if (!active[u]) continue;
      for (unsigned v = u + 1; v < n; v++) {
        if (active[v] && mult[u][v] > 1) {
          unsigned extra = mult[u][v] - 1;
          mult[u][v] = 1;
          mult[v][u] = 1;
          deg[u] -= extra;
          deg[v] -= extra;
          changed = true;
        }
      }
    }

    // 2. Leaf / isolated vertex removal (deg <= 1) and series reduction (deg == 2)
    for (unsigned v = 0; v < n; v++) {
      if (!active[v]) continue;

      if (deg[v] == 0) {
        active[v] = false;
        remaining--;
        changed = true;
      } else if (deg[v] == 1) {
        for (unsigned u = 0; u < n; u++) {
          if (active[u] && mult[v][u] > 0) {
            deg[u] -= mult[v][u];
            mult[v][u] = 0;
            mult[u][v] = 0;
            break;
          }
        }
        deg[v] = 0;
        active[v] = false;
        remaining--;
        changed = true;
      } else if (deg[v] == 2) {
        // Check if v has 2 distinct neighbors (a single parallel pair was already merged above)
        unsigned nbr[2], count = 0;
        for (unsigned u = 0; u < n && count < 2; u++)
          if (active[u] && mult[v][u] == 1)
            nbr[count++] = u;

        if (count == 2) {
          unsigned a = nbr[0], b = nbr[1];
          mult[v][a] = mult[a][v] = 0;
          mult[v][b] = mult[b][v] = 0;
          mult[a][b]++;
          mult[b][a]++;
          deg[v] = 0;
          active[v] = false;
          remaining--;
          changed = true;
        }
      }
    }
  }

  return remaining == 0;
}

bool is_triangle_free(const Graph *g) {
  return is_valid(g) && countTriangles(g) == 0;
}

bool is_simple_undirected(const Graph *g) {
  return is_valid(g) && is_undirected(g) && !has_self_loops(g) && !has_parallel_edges(g);
}

bool is_cubic_planar(const Graph *g) {
  return is_simple_undirected(g) && g->size > 0 && is_k_regular(g, 3) && is_planar(g);
}

bool is_distance_hereditary(const Graph *g) {
  if (!is_simple_undirected(g)) return false;

  unsigned n = g->size;
  if (n <= 4) return true;

  bool active[n];
  for (unsigned i = 0; i < n; i++) active[i] = true;

  unsigned remaining = n;
  while (remaining > 1) {
    bool reduced = false;

    for (unsigned u = 0; u < n && !reduced; u++) {
      if (!active[u]) continue;

      // Count active neighbors of u
      unsigned deg_u = 0;
      for (unsigned w = 0; w < n; w++)
        if (active[w] && has_undirected_edge(g, u, w)) deg_u++;

      // Isolated or pendant vertex (degree 0 or 1 in active subgraph)
      if (deg_u <= 1) {
        active[u] = false;
        remaining--;
        reduced = true;
        break;
      }

      // Check if u has an active twin v (false twin or true twin)
      for (unsigned v = u + 1; v < n; v++) {
        if (!active[v]) continue;

        bool twin = true;
        for (unsigned w = 0; w < n; w++) {
          if (!active[w] || w == u || w == v) continue;
          if (has_undirected_edge(g, u, w) != has_undirected_edge(g, v, w)) {
            twin = false;
            break;
          }
        }

        if (twin) {
          active[v] = false;
          remaining--;
          reduced = true;
          break;
        }
      }
    }

    if (!reduced) return false;
  }

  return true;
}

static bool udg_is_valid_realization(const Graph *g, const double *x, const double *y) {
  const double eps = 1e-6;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = u + 1; v < g->size; v++) {
      double dx = x[u] - x[v];
      double dy = y[u] - y[v];
      double d2 = dx * dx + dy * dy;
      bool adj = has_undirected_edge(g, u, v);
      if (adj && d2 > 1.0 + eps) return false;
      if (!adj && d2 <= 1.0 - eps) return false;
    }
  return true;
}

bool is_unit_disk_graph(const Graph *g) {
  if (!is_simple_undirected(g)) return false;

  unsigned n = g->size;
  if (n <= 6) return true;

  // Necessary condition: every unit disk graph is K_{1,6}-free
  Graph *k16 = create_star_graph(7);
  if (k16) {
    bool has_k16 = has_induced_subgraph(k16, g);
    delete_graph(k16);
    if (has_k16) return false;
  }

  // Deterministic multi-start spring/repulsion relaxation in R^2
  // Uses Weyl/golden-ratio quasi-Monte Carlo sequences (no PRNG or bit ops)
  const unsigned restarts = 40;
  const unsigned max_steps = 4000;
  const double margin = 0.02;
  const double phi_x = 0.6180339887498949;
  const double phi_y = 0.38196601125010515;

  double x[n], y[n], fx[n], fy[n];

  for (unsigned r = 0; r < restarts; r++) {
    for (unsigned i = 0; i < n; i++) {
      double idx = (double)(r * n + i + 1);
      double jx = (fmod(idx * phi_x, 1.0) - 0.5) * 0.4;
      double jy = (fmod(idx * phi_y, 1.0) - 0.5) * 0.4;
      double angle = (2.0 * M_PI * (double)i) / (double)n;
      x[i] = 0.6 * cos(angle) + jx;
      y[i] = 0.6 * sin(angle) + jy;
    }

    for (unsigned step = 0; step < max_steps; step++) {
      if (udg_is_valid_realization(g, x, y)) return true;

      for (unsigned i = 0; i < n; i++) fx[i] = fy[i] = 0.0;

      double lr = 0.08 * (1.0 - (double)step / (double)max_steps) + 0.002;
      bool violated = false;

      for (unsigned u = 0; u < n; u++)
        for (unsigned v = u + 1; v < n; v++) {
          double dx = x[v] - x[u];
          double dy = y[v] - y[u];
          double d = hypot(dx, dy);
          if (d < 1e-9) {
            dx = 1e-4;
            dy = 0.0;
            d = 1e-4;
          }

          bool adj = has_undirected_edge(g, u, v);
          if (adj && d > 1.0 - margin) {
            double push = d - (1.0 - margin);
            fx[u] += push * (dx / d);
            fy[u] += push * (dy / d);
            fx[v] -= push * (dx / d);
            fy[v] -= push * (dy / d);
            violated = true;
          } else if (!adj && d < 1.0 + margin) {
            double push = (1.0 + margin) - d;
            fx[u] -= push * (dx / d);
            fy[u] -= push * (dy / d);
            fx[v] += push * (dx / d);
            fy[v] += push * (dy / d);
            violated = true;
          }
        }

      if (!violated && udg_is_valid_realization(g, x, y)) return true;

      for (unsigned i = 0; i < n; i++) {
        x[i] += lr * fx[i];
        y[i] += lr * fy[i];
      }
    }

    if (udg_is_valid_realization(g, x, y)) return true;
  }

  return false;
}

static bool circle_graph_backtrack(
    const Graph *g,
    unsigned n,
    unsigned pos,
    int circle[2 * n],
    int first_pos[n],
    int second_pos[n],
    unsigned next_vertex) {
  if (pos == 2 * n) return true;

  // Option 1: Close an already-opened chord v at position 'pos'
  for (unsigned v = 0; v < next_vertex; v++) {
    if (second_pos[v] != -1) continue;

    // Verify intersection with every already-closed chord u:
    // u and v alternate (interlace) iff first_pos[u] < first_pos[v] < second_pos[u] < pos
    // (since first_pos[v] < pos and second_pos[u] < pos are already guaranteed).
    bool ok = true;
    for (unsigned u = 0; u < next_vertex; u++) {
      if (u == v || second_pos[u] == -1) continue;
      bool interlace = (first_pos[u] < first_pos[v] && first_pos[v] < second_pos[u]) ||
                       (first_pos[v] < first_pos[u] && first_pos[u] < (int)pos);
      if (interlace != has_undirected_edge(g, u, v)) {
        ok = false;
        break;
      }
    }

    if (ok) {
      circle[pos] = (int)v;
      second_pos[v] = (int)pos;
      if (circle_graph_backtrack(g, n, pos + 1, circle, first_pos, second_pos, next_vertex))
        return true;
      second_pos[v] = -1;
      circle[pos] = -1;
    }
  }

  // Option 2: Open the next unused vertex chord at position 'pos'
  // (Symmetry breaking: first appearances of vertices always occur in order 0, 1, ..., n-1)
  if (next_vertex < n) {
    unsigned v = next_vertex;
    circle[pos] = (int)v;
    first_pos[v] = (int)pos;
    if (circle_graph_backtrack(g, n, pos + 1, circle, first_pos, second_pos, next_vertex + 1))
      return true;
    first_pos[v] = -1;
    circle[pos] = -1;
  }

  return false;
}

bool is_circle_graph(const Graph *g) {
  if (!is_simple_undirected(g)) return false;

  unsigned n = g->size;
  if (n <= 5) return true;

  int circle[2 * n];
  int first_pos[n];
  int second_pos[n];
  for (unsigned i = 0; i < 2 * n; i++) circle[i] = -1;
  for (unsigned i = 0; i < n; i++) {
    first_pos[i] = -1;
    second_pos[i] = -1;
  }

  return circle_graph_backtrack(g, n, 0, circle, first_pos, second_pos, 0);
}

bool is_apex_graph(const Graph *g) {
  if (!is_valid(g)) return false;
  if (g->size <= 5) return true;
  if (is_planar(g)) return true;

  for (unsigned v = 0; v < g->size; v++) {
    Graph *sub = create_graph_without_vertex(g, v);
    if (!sub) return false;

    bool planar = is_planar(sub);
    delete_graph(sub);

    if (planar) return true;
  }

  return false;
}

static bool halin_is_valid_decomposition(const Graph *g, const bool *is_cycle_edge, unsigned m, const unsigned *eu, const unsigned *ev) {
  unsigned n = g->size;
  Graph *tree = create_graph(n);
  Graph *cycle = create_graph(n);
  if (!tree || !cycle) {
    delete_graph(tree);
    delete_graph(cycle);
    return false;
  }

  for (unsigned e = 0; e < m; e++) {
    if (is_cycle_edge[e])
      add_undirected_edge(cycle, eu[e], ev[e]);
    else
      add_undirected_edge(tree, eu[e], ev[e]);
  }

  // 1. T must be an undirected tree with no vertices of degree 2
  bool valid_tree = is_undirected_tree(tree);
  unsigned leaf_count = 0;
  bool is_leaf[n] = {};
  if (valid_tree) {
    for (unsigned v = 0; v < n; v++) {
      unsigned d = get_out_degree(tree, v);
      if (d == 2) {
        valid_tree = false;
        break;
      }
      if (d == 1) {
        is_leaf[v] = true;
        leaf_count++;
      }
    }
  }

  // 2. C must be a single cycle spanning all leaves of T (and no internal vertices of T)
  bool valid_cycle = false;
  if (valid_tree && leaf_count >= 3) {
    Graph *cycle_sub = create_induced_subgraph(cycle, is_leaf);
    bool no_internal_edges = true;
    for (unsigned v = 0; v < n; v++)
      if (!is_leaf[v] && get_out_degree(cycle, v) != 0) {
        no_internal_edges = false;
        break;
      }

    valid_cycle = no_internal_edges && cycle_sub && isCycleGraph(cycle_sub);
    delete_graph(cycle_sub);
  }

  delete_graph(tree);
  delete_graph(cycle);
  return valid_tree && valid_cycle;
}

static bool halin_search_cycle_edges(
    const Graph *g,
    unsigned m,
    const unsigned *eu,
    const unsigned *ev,
    unsigned idx,
    unsigned chosen,
    unsigned target_cycle_edges,
    bool *is_cycle_edge) {
  if (chosen == target_cycle_edges)
    return halin_is_valid_decomposition(g, is_cycle_edge, m, eu, ev);
  if (idx == m || chosen + (m - idx) < target_cycle_edges)
    return false;

  is_cycle_edge[idx] = true;
  if (halin_search_cycle_edges(g, m, eu, ev, idx + 1, chosen + 1, target_cycle_edges, is_cycle_edge))
    return true;

  is_cycle_edge[idx] = false;
  return halin_search_cycle_edges(g, m, eu, ev, idx + 1, chosen, target_cycle_edges, is_cycle_edge);
}

bool is_halin_graph(const Graph *g) {
  if (!is_simple_undirected(g)) return false;

  unsigned n = g->size;
  if (n < 4) return false;

  for (unsigned v = 0; v < n; v++)
    if (get_out_degree(g, v) < 3) return false;

  if (!is_planar(g) || !is_k_connected(g, 3)) return false;

  unsigned m = count_undirected_edges(g);
  if (m < n + 2 || m > 2 * n - 2) return false;

  unsigned target_cycle_edges = m - (n - 1);
  unsigned eu[m], ev[m];
  unsigned e = 0;
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = u + 1; v < n; v++)
      if (has_undirected_edge(g, u, v)) {
        eu[e] = u;
        ev[e] = v;
        e++;
      }

  bool is_cycle_edge[m] = {};
  return halin_search_cycle_edges(g, m, eu, ev, 0, 0, target_cycle_edges, is_cycle_edge);
}

static bool toroidal_is_genus_at_most_one(
    unsigned n,
    unsigned m,
    unsigned components,
    const unsigned deg[n],
    const unsigned rotation[n][n],
    const unsigned dart_u[2 * m],
    const unsigned dart_v[2 * m],
    const unsigned dart_id[n][n]) {
  unsigned next_dart[2 * m];
  for (unsigned d = 0; d < 2 * m; d++) {
    unsigned a = dart_u[d], b = dart_v[d];
    unsigned pos = 0;
    while (rotation[b][pos] != a) pos++;
    unsigned c = rotation[b][(pos + 1) % deg[b]];
    next_dart[d] = dart_id[b][c];
  }

  bool visited[2 * m] = {};
  unsigned faces = 0;
  for (unsigned d = 0; d < 2 * m; d++)
    if (!visited[d]) {
      faces++;
      for (unsigned curr = d; !visited[curr]; curr = next_dart[curr])
        visited[curr] = true;
    }

  // Euler's formula on an orientable surface of genus g_surf: V - E + F = 1 + C - 2 * g_surf
  // For toroidal graphs (g_surf <= 1): V - E + F >= C - 1  <=>  n + faces + 1 >= m + components
  return n + faces + 1 >= m + components;
}

static bool toroidal_search_rotations(
    unsigned v,
    unsigned pos,
    unsigned n,
    unsigned m,
    unsigned components,
    const unsigned deg[n],
    const unsigned neighbors[n][n],
    bool used[n][n],
    unsigned rotation[n][n],
    const unsigned dart_u[2 * m],
    const unsigned dart_v[2 * m],
    const unsigned dart_id[n][n]) {
  if (v == n)
    return toroidal_is_genus_at_most_one(n, m, components, deg, rotation, dart_u, dart_v, dart_id);

  // Move to the next vertex once all neighbors of v are ordered
  if (pos == deg[v])
    return toroidal_search_rotations(v + 1, 0, n, m, components, deg, neighbors, used, rotation, dart_u, dart_v, dart_id);

  // Symmetry breaking: fix rotation[v][0] = neighbors[v][0] for every vertex with deg[v] > 0
  if (pos == 0) {
    rotation[v][0] = neighbors[v][0];
    used[v][0] = true;
    bool ok = toroidal_search_rotations(v, 1, n, m, components, deg, neighbors, used, rotation, dart_u, dart_v, dart_id);
    used[v][0] = false;
    return ok;
  }

  for (unsigned i = 1; i < deg[v]; i++) {
    if (used[v][i]) continue;
    used[v][i] = true;
    rotation[v][pos] = neighbors[v][i];
    if (toroidal_search_rotations(v, pos + 1, n, m, components, deg, neighbors, used, rotation, dart_u, dart_v, dart_id))
      return true;
    used[v][i] = false;
  }

  return false;
}

bool is_toroidal(const Graph *g) {
  if (!is_valid(g)) return false;
  if (is_planar(g)) return true;

  Graph *u = createUnderlying(g);
  if (!u) return false;

  unsigned n = u->size;
  unsigned m = count_undirected_edges(u);
  unsigned components = count_components(u);

  // Necessary Euler edge bound for simple toroidal graphs: E <= 3 * (V - C + 1)
  if (m > 3 * (n - components + 1)) {
    delete_graph(u);
    return false;
  }

  unsigned deg[n] = {};
  unsigned neighbors[n][n];
  unsigned dart_u[2 * m], dart_v[2 * m], dart_count = 0;
  unsigned dart_id[n][n];

  for (unsigned a = 0; a < n; a++) {
    for (unsigned b = 0; b < n; b++) {
      if (has_undirected_edge(u, a, b)) {
        neighbors[a][deg[a]++] = b;
        dart_u[dart_count] = a;
        dart_v[dart_count] = b;
        dart_id[a][b] = dart_count++;
      }
    }
  }

  bool used[n][n] = {};
  unsigned rotation[n][n] = {};
  bool result = toroidal_search_rotations(0, 0, n, m, components, deg, neighbors, used, rotation, dart_u, dart_v, dart_id);

  delete_graph(u);
  return result;
}

bool is_ore_graph(const Graph *g) {
  if (!is_simple_undirected(g) || g->size < 3) return false;

  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = u + 1; v < g->size; v++)
      if (!has_undirected_edge(g, u, v) && get_out_degree(g, u) + get_out_degree(g, v) < g->size)
        return false;

  return true;
}

bool has_induced_net(const Graph *g) {
  for (unsigned a = 0; a < g->size; a++)
    for (unsigned b = a + 1; b < g->size; b++) {
      if (!has_undirected_edge(g, a, b)) continue;
      for (unsigned c = b + 1; c < g->size; c++) {
        if (!has_undirected_edge(g, a, c) || !has_undirected_edge(g, b, c)) continue;
        for (unsigned x = 0; x < g->size; x++) {
          if (x == a || x == b || x == c) continue;
          if (!has_undirected_edge(g, a, x) || has_undirected_edge(g, b, x) || has_undirected_edge(g, c, x)) continue;
          for (unsigned y = 0; y < g->size; y++) {
            if (y == a || y == b || y == c || y == x) continue;
            if (!has_undirected_edge(g, b, y) || has_undirected_edge(g, a, y) || has_undirected_edge(g, c, y) || has_undirected_edge(g, x, y)) continue;
            for (unsigned z = 0; z < g->size; z++) {
              if (z == a || z == b || z == c || z == x || z == y) continue;
              if (has_undirected_edge(g, c, z) && !has_undirected_edge(g, a, z) && !has_undirected_edge(g, b, z) && !has_undirected_edge(g, x, z) && !has_undirected_edge(g, y, z))
                return true;
            }
          }
        }
      }
    }
  return false;
}

bool is_claw_and_net_free(const Graph *g) {
  return is_simple_undirected(g) && is_claw_free(g) && !has_induced_net(g);
}



bool is_clique(const Graph *g, const bool *set) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!set) return false;
  for (unsigned u = 0; u < g->size; u++)
    if (set[u])
      for (unsigned v = u + 1; v < g->size; v++)
        if (set[v])
          if (!has_directed_edge(g, u, v) || !has_directed_edge(g, v, u))
            return false;
  return true;
}

bool is_maximal_clique(const Graph *g, const bool *set) {
  if (!g) return false;
  if (g->size == 0) return true;
  if (!is_clique(g, set)) return false;
  for (unsigned v = 0; v < g->size; v++)
    if (!set[v] && is_clique_extension(g, set, v))
      return false;
  return true;
}

bool is_maximum_clique(const Graph *g, const bool *set) {
  return is_clique(g, set) && count_subset_elements(g->size, set) == calculate_clique_number(g);
}

bool isIndependentSet(const Graph *g, const bool *set) {
  if (!g || !g->edges || !set) return true;
  for (unsigned u = 0; u < g->size; u++)
    if (set[u])
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination < g->size && set[e->destination])
          return false;
  return true;
}

bool isVertexCover(const Graph *g, const bool *set) {
  if (!g || !g->edges) return true;
  for (unsigned u = 0; u < g->size; u++)
    if (!set || !set[u])
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (!set || e->destination >= g->size || !set[e->destination])
          return false;
  return true;
}

bool is_dominating_set(const Graph *g, const bool *set) {
  if (!g || (g->size > 0 && (!g->edges || !set))) return false;
  for (unsigned v = 0; v < g->size; v++)
    if (!is_dominated_vertex(g, set, v))
      return false;
  return true;
}

bool is_total_dominating_set(const Graph *g, const bool *set) {
  if (!g || (g->size > 0 && (!g->edges || !set))) return false;
  for (unsigned v = 0; v < g->size; v++)
    if (!is_totally_dominated_vertex(g, set, v))
      return false;
  return true;
}

bool is_dominated_vertex(const Graph *g, const bool *set, unsigned v) {
  if (!g || !g->edges || !set || v >= g->size) return false;
  if (set[v]) return true;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (set[e->destination])
      return true;
  return false;
}

bool is_totally_dominated_vertex(const Graph *g, const bool *set, unsigned v) {
  if (!g || !g->edges || !set || v >= g->size) return false;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < g->size && set[e->destination])
      return true;
  return false;
}

bool is_connected_dominating(const Graph *g, const bool *set) {
  if (!is_valid(g) || g->size == 0 || !set) return false;
  if (count_subset_elements(g->size, set) == 0 || !is_dominating_set(g, set)) return false;

  Graph *sub = create_induced_subgraph(g, set);
  if (!sub) return false;

  bool connected = is_weakly_connected(sub);
  delete_graph(sub);
  return connected;
}

bool is_independent_dominating(const Graph *g, const bool *set) {
  if (!is_valid(g) || (g->size > 0 && !set)) return false;

  for (unsigned u = 0; u < g->size; u++) {
    if (set[u]) {
      for (unsigned v = 0; v < g->size; v++)
        if (v != u && set[v] && (has_directed_edge(g, u, v) || has_directed_edge(g, v, u)))
          return false;
    } else {
      bool dominated = false;
      for (unsigned v = 0; v < g->size; v++)
        if (set[v] && has_directed_edge(g, v, u)) {
          dominated = true;
          break;
        }
      if (!dominated) return false;
    }
  }
  return true;
}

bool is_feedback_vertex_set(const Graph *g, const bool *set) {
  if (!is_valid(g) || (g->size > 0 && !set)) return false;

  bool kept[g->size];
  for (unsigned v = 0; v < g->size; v++) kept[v] = !set[v];

  Graph *subgraph = create_induced_subgraph(g, kept);
  if (!subgraph) return false;

  bool acyclic = !has_directed_cycle(subgraph);
  delete_graph(subgraph);
  return acyclic;
}

bool is_vertex_cut(const Graph *g, const bool *set) {
  if (!is_valid(g) || (g->size > 0 && !set)) return false;

  bool kept[g->size];
  for (unsigned v = 0; v < g->size; v++) kept[v] = !set[v];

  Graph *sub = create_induced_subgraph(g, kept);
  if (!sub) return false;

  bool cut = sub->size > 1 && !is_weakly_connected(sub);
  delete_graph(sub);
  return cut;
}

bool is_resolving_set(const Graph *g, const bool *set) {
  if (!is_valid(g) || (g->size > 0 && !set)) return false;
  if (g->size <= 1) return true;

  unsigned **dist = calculate_all_pairs_unweighted_distances(g);
  if (!dist) return false;

  bool resolving = true;
  for (unsigned u = 0; u < g->size && resolving; u++)
    for (unsigned v = u + 1; v < g->size && resolving; v++) {
      bool distinguished = false;
      for (unsigned w = 0; w < g->size; w++)
        if (set[w] && dist[u][w] != dist[v][w]) {
          distinguished = true;
          break;
        }
      if (!distinguished) resolving = false;
    }

  free_unsigned_matrix(g->size, dist);
  return resolving;
}

bool is_bipartite_vertex_subset(const Graph *g, const bool *subset) {
    Graph *sub = create_induced_subgraph(g, subset);
    bool result = is_bipartite(sub);
    delete_graph(sub);
    return result;
}

bool is_clique_extension(const Graph *g, const bool *set, unsigned v) {
  if (!g || !g->edges || !set || v >= g->size) return false;
  for (unsigned u = 0; u < g->size; u++)
    if (set[u] && !has_undirected_edge(g, u, v))
      return false;
  return true;
}

bool is_roman_dominating_set(const Graph *g, const char *set) {
  if (!g || (g->size > 0 && !set)) return false;
  for (unsigned v = 0; v < g->size; v++)
    if (set[v] < 0 || set[v] > 2 || !is_roman_dominated_vertex(g, set, v))
      return false;
  return true;
}

bool is_roman_dominated_vertex(const Graph *g, const char *set, unsigned v) {
  if (!g || !g->edges || !set || v >= g->size) return false;
  if (set[v] == 1 || set[v] == 2) return true;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < g->size && set[e->destination] == 2)
      return true;
  return false;
}

bool is_k_regular(const Graph *g, unsigned k) {
  if (!g) return true;
  for (unsigned v = 0; v < g->size; v++)
    if (getInDegree(g, v) != k || get_out_degree(g, v) != k)
      return false;
  return true;
}

bool is_k_connected(const Graph *g, unsigned k) {
  return g && g->size > k && calculate_vertex_connectivity(g) >= k;
}

static bool is_k_partite_rec(const Graph *g, unsigned k, unsigned v, unsigned max_color, unsigned colors[g->size]) {
  if (v == g->size) return true;

  unsigned limit = max_color + 1 < k ? max_color + 1 : k - 1;
  for (unsigned c = 0; c <= limit; c++) {
    bool conflict = false;
    for (unsigned u = 0; u < v; u++)
      if (colors[u] == c && (has_directed_edge(g, u, v) || has_directed_edge(g, v, u))) {
        conflict = true;
        break;
      }

    if (!conflict) {
      colors[v] = c;
      if (is_k_partite_rec(g, k, v + 1, c > max_color ? c : max_color, colors))
        return true;
    }
  }
  return false;
}

bool is_k_partite(const Graph *g, unsigned k) {
  if (!is_valid(g) || has_self_loops(g)) return false;
  if (g->size == 0) return true;
  if (k == 0) return false;
  if (k >= g->size) return true;

  unsigned colors[g->size];
  colors[0] = 0;
  return is_k_partite_rec(g, k, 1, 0, colors);
}

bool is_isolated(const Graph *g, unsigned v) {
  return get_out_degree(g, v) == 0 && getInDegree(g, v) == 0;
}

bool is_source(const Graph *g, unsigned v) {
  return getInDegree(g, v) == 0 && get_out_degree(g, v) > 0;
}

bool is_sink(const Graph *g, unsigned v) {
  return get_out_degree(g, v) == 0 && getInDegree(g, v) > 0;
}

bool is_source_leaf(const Graph *g, unsigned v) {
  return getInDegree(g, v) == 0 && get_out_degree(g, v) == 1;
}

bool is_sink_leaf(const Graph *g, unsigned v) {
  return get_out_degree(g, v) == 0 && getInDegree(g, v) == 1;
}

bool isUniversalSource(const Graph *g, unsigned v) {
  return g && getInDegree(g, v) == 0 && get_out_degree(g, v) == g->size - 1;
}

bool isUniversalSink(const Graph *g, unsigned v) {
  return g && get_out_degree(g, v) == 0 && getInDegree(g, v) == g->size - 1;
}

bool isDirectedLeaf(const Graph *g, unsigned v) {
  return get_out_degree(g, v) + getInDegree(g, v) == 1;
}

bool is_undirected_leaf(const Graph *g, unsigned v) {
  return get_out_degree(g, v) == 1 && getInDegree(g, v) == 1;
}

bool can_reach_all(const Graph *g, unsigned v) {
  return calculateUnweightedEccentricity(g, v) < UINT_MAX;
}

bool isArticulationVertex(const Graph *g, unsigned v) {
  Graph *g2 = copy_graph(g);
  deleteVertex(g2, v);
  unsigned n = count_components(g2);
  delete_graph(g2);
  return n > count_components(g);
}

bool is_simplicial(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return false;
  bool *neighbors = getOutNeighbors(g, v);
  if (!neighbors) return false;
  neighbors[v] = false;
  bool simplicial = is_clique(g, neighbors);
  free(neighbors);
  return simplicial;
}

bool is_simple_vertex(const Graph *g, unsigned v) {
  if (!is_valid(g) || !is_undirected(g) || v >= g->size) return false;
  for (unsigned x = 0; x < g->size; x++)
    if (x == v || has_directed_edge(g, v, x))
      for (unsigned y = 0; y < g->size; y++)
        if (y == v || has_directed_edge(g, v, y)) {
          bool x_sub_y = true, y_sub_x = true;
          for (unsigned z = 0; z < g->size; z++) {
            bool xz = (z == x) || has_directed_edge(g, x, z);
            bool yz = (z == y) || has_directed_edge(g, y, z);
            if (xz && !yz) x_sub_y = false;
            if (yz && !xz) y_sub_x = false;
          }
          if (!x_sub_y && !y_sub_x) return false;
        }
  return true;
}

bool has_directed_edge(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return false;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination == v)
      return true;
  return false;
}

bool has_undirected_edge(const Graph *g, unsigned u, unsigned v) {
  return has_directed_edge(g, u, v) && has_directed_edge(g, v, u);
}

bool has_path(const Graph *g, unsigned u, unsigned v) {
  if (!g || u >= g->size || v >= g->size) return false;
  bool *reachable = getVerticesReachableFrom(g, u);
  if (!reachable) return false;
  bool result = reachable[v];
  free(reachable);
  return result;
}

bool have_common_neighbors(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size || u == v) return false;
  for (Edge *e1 = g->edges[u]; e1; e1 = e1->next)
    for (Edge *e2 = g->edges[v]; e2; e2 = e2->next)
      if (u != e1->destination && v != e2->destination && e1->destination == e2->destination)
        return true;
  return false;
}

bool is_directed_bridge(const Graph *g, unsigned u, unsigned v) {
  Graph *g2 = copy_graph(g);
  delete_first_directed_edge(g2, u, v);
  unsigned n = count_components(g2);
  delete_graph(g2);
  return n > count_components(g);
}

bool is_undirected_bridge(const Graph *g, unsigned u, unsigned v) {
  if (!has_undirected_edge(g, u, v)) return false;
  Graph *copy = copy_graph(g);
  delete_first_undirected_edge(copy, u, v);
  bool bridge = count_components(copy) > count_components(g);
  delete_graph(copy);
  return bridge;
}

bool is_triangle(const Graph *g, unsigned u, unsigned v, unsigned w) {
  return u != v && v != w && w != u && has_directed_edge(g, u, v) && has_directed_edge(g, v, w) && has_directed_edge(g, w, u);
}

bool has_weighted_directed_edge(const Graph *g, unsigned u, unsigned v, double weight) {
  if (!g || !g->edges || u >= g->size) return false;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination == v && e->weight == weight)
      return true;
  return false;
}

bool has_weighted_undirected_edge(const Graph *g, unsigned u, unsigned v, double weight) {
  return has_weighted_directed_edge(g, u, v, weight) && has_weighted_directed_edge(g, v, u, weight);
}

bool dijkstra_shortest_paths(const Graph *g, unsigned source, double dist[], unsigned prev[], unsigned count[]) {
  if (!is_valid(g) || source >= g->size || has_negative_weights(g)) return false;

  bool visited[g->size];
  for (unsigned v = 0; v < g->size; v++) {
    visited[v] = false;
    if (dist) dist[v] = INFINITY;
    if (prev) prev[v] = UINT_MAX;
    if (count) count[v] = 0;
  }

  double local_dist[g->size];
  for (unsigned v = 0; v < g->size; v++) local_dist[v] = INFINITY;
  local_dist[source] = 0.0;

  if (dist) dist[source] = 0.0;
  if (count) count[source] = 1;

  for (unsigned step = 0; step < g->size; step++) {
    unsigned u = g->size;
    double best = INFINITY;
    for (unsigned v = 0; v < g->size; v++)
      if (!visited[v] && local_dist[v] < best) {
        best = local_dist[v];
        u = v;
      }

    if (u == g->size) break;
    visited[u] = true;

    for (Edge *e = g->edges[u]; e; e = e->next) {
      unsigned v = e->destination;
      double candidate = local_dist[u] + e->weight;
      if (candidate < local_dist[v]) {
        local_dist[v] = candidate;
        if (dist) dist[v] = candidate;
        if (prev) prev[v] = u;
        if (count) count[v] = count[u];
      } else if (count && candidate == local_dist[v]) {
        count[v] += count[u];
      }
    }
  }

  return true;
}

bool floyd_warshall_with_paths(const Graph *g, unsigned n, double dist[n][n], unsigned next[n][n]) {
  if (!is_valid(g) || n != g->size || !dist) return false;

  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++) {
      dist[u][v] = (u == v) ? 0.0 : INFINITY;
      if (next) next[u][v] = (u == v) ? v : UINT_MAX;
    }

  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->weight < dist[u][e->destination]) {
        dist[u][e->destination] = e->weight;
        if (next) next[u][e->destination] = e->destination;
      }

  for (unsigned w = 0; w < n; w++)
    for (unsigned u = 0; u < n; u++)
      for (unsigned v = 0; v < n; v++)
        if (isfinite(dist[u][w]) && isfinite(dist[w][v]) && dist[u][w] + dist[w][v] < dist[u][v]) {
          dist[u][v] = dist[u][w] + dist[w][v];
          if (next) next[u][v] = next[u][w];
        }

  for (unsigned v = 0; v < n; v++)
    if (dist[v][v] < 0.0)
      return false;

  return true;
}

bool is_proper_coloring(const Graph *g, const unsigned *coloring) {
  if (!g || (g->size > 0 && (!g->edges || !coloring))) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination >= g->size || coloring[v] == coloring[e->destination])
        return false;
  return true;
}

bool is_proper_edge_coloring(const Graph *g, const unsigned *coloring) {
  if (!g || (g->size > 0 && (!g->edges || !coloring))) return false;
  unsigned i = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e1 = g->edges[u]; e1; e1 = e1->next) {
      if (u == e1->destination) return false;
      if (u > e1->destination) continue;
      unsigned j = 0;
      for (unsigned v = 0; v < g->size; v++)
        for (Edge *e2 = g->edges[v]; e2; e2 = e2->next) {
          if (v > e2->destination) continue;
          if (i < j && coloring[i] == coloring[j])
            if (u == v || u == e2->destination || e1->destination == v || e1->destination == e2->destination)
              return false;
          j++;
        }
      i++;
    }
  return true;
}

bool is_star_coloring(const Graph *g, const unsigned *coloring) {
  if (!is_valid(g) || (g->size > 0 && !coloring)) return false;
  if (!is_proper_coloring(g, coloring)) return false;

  for (unsigned a = 0; a < g->size; a++)
    for (Edge *e1 = g->edges[a]; e1; e1 = e1->next) {
      unsigned b = e1->destination;
      if (b == a) continue;
      for (Edge *e2 = g->edges[b]; e2; e2 = e2->next) {
        unsigned c = e2->destination;
        if (c == a || c == b || coloring[c] != coloring[a]) continue;
        for (Edge *e3 = g->edges[c]; e3; e3 = e3->next) {
          unsigned d = e3->destination;
          if (d != a && d != b && d != c && coloring[d] == coloring[b])
            return false;
        }
      }
    }

  return true;
}

static bool has_bicolored_cycle_dfs(const Graph *g, const unsigned *coloring, unsigned u, unsigned parent, unsigned c1, unsigned c2, bool *visited) {
  visited[u] = true;
  for (Edge *e = g->edges[u]; e; e = e->next) {
    unsigned v = e->destination;
    if (v == parent || (coloring[v] != c1 && coloring[v] != c2)) continue;
    if (visited[v]) return true;
    if (has_bicolored_cycle_dfs(g, coloring, v, u, c1, c2, visited)) return true;
  }
  return false;
}

bool is_acyclic_coloring(const Graph *g, const unsigned *coloring) {
  if (!is_valid(g) || (g->size > 0 && !coloring)) return false;
  if (!is_proper_coloring(g, coloring)) return false;

  bool visited[g->size];
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = u + 1; v < g->size; v++) {
      if (coloring[u] == coloring[v]) continue;
      for (unsigned i = 0; i < g->size; i++) visited[i] = false;
      if (has_bicolored_cycle_dfs(g, coloring, u, UINT_MAX, coloring[u], coloring[v], visited))
        return false;
    }

  return true;
}

bool is_hadwiger_partition(const Graph *g, const unsigned *partition) {
  unsigned k = get_max_array_value(g->size, partition) + 1;
  for (unsigned c = 0; c < k; c++) {
    bool in_partition[g->size];
    bool has_vertex = false;
    for (unsigned v = 0; v < g->size; v++) {
      in_partition[v] = (partition[v] == c);
      if (in_partition[v]) has_vertex = true;
    }
    if (!has_vertex) return false;
    Graph *sub = create_induced_subgraph(g, in_partition);
    bool conn = is_connected(sub);
    delete_graph(sub);
    if (!conn) return false;
  }
  for (unsigned c1 = 0; c1 < k; c1++)
    for (unsigned c2 = c1 + 1; c2 < k; c2++) {
      bool adjacent = false;
      for (unsigned u = 0; u < g->size && !adjacent; u++)
        if (partition[u] == c1)
          for (unsigned v = 0; v < g->size && !adjacent; v++)
            if (partition[v] == c2 && has_undirected_edge(g, u, v)) adjacent = true;
      if (!adjacent) return false;
    }
  return true;
}

bool is_k33_partition(const Graph *g, const unsigned *partition) {
  if (!is_valid(g) || !partition || g->size < 6 || !is_simple_undirected(g))
    return false;

  for (unsigned c = 0; c < 6; c++) {
    bool in_partition[g->size];
    bool non_empty = false;
    for (unsigned v = 0; v < g->size; v++) {
      in_partition[v] = (partition[v] == c);
      if (in_partition[v]) non_empty = true;
    }
    if (!non_empty) return false;
    Graph *subgraph = create_induced_subgraph(g, in_partition);
    bool connected = subgraph && is_connected(subgraph);
    delete_graph(subgraph);
    if (!connected) return false;
  }

  for (unsigned a = 0; a < 3; a++)
    for (unsigned b = 3; b < 6; b++) {
      bool adjacent = false;
      for (unsigned u = 0; u < g->size && !adjacent; u++)
        if (partition[u] == a)
          for (unsigned v = 0; v < g->size && !adjacent; v++)
            if (partition[v] == b && has_undirected_edge(g, u, v))
              adjacent = true;
      if (!adjacent) return false;
    }

  return true;
}

bool is_topological_sort(const Graph *g, const unsigned *sequence) {
  if (!is_valid(g) || !is_valid_permutation(g->size, sequence)) return false;
  if (g->size == 0) return true;

  unsigned position[g->size];
  for (unsigned i = 0; i < g->size; i++)
    position[sequence[i]] = i;

  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (position[v] >= position[e->destination])
        return false;

  return true;
}

bool is_valid_matching(const Graph *g, const unsigned *matching) {
  if (!is_valid(g) || (g->size > 0 && !matching)) return false;
  for (unsigned v = 0; v < g->size; v++) {
    if (matching[v] == v) return false;
    if (matching[v] < g->size) {
      if (matching[matching[v]] != v) return false;
      if (!has_directed_edge(g, v, matching[v])) return false;
    }
  }
  return true;
}

bool is_maximal_matching(const Graph *graph, const unsigned *matching) {
  if (!graph || (graph->size > 0 && (!graph->edges || !matching))) return false;
  for (unsigned vertex = 0; vertex < graph->size; vertex++) {
    bool found = false;
    for (Edge *edge = graph->edges[vertex]; edge; edge = edge->next) {
      if (edge->destination >= graph->size) return false;
      if (matching[vertex] >= graph->size && matching[edge->destination] >= graph->size && vertex != edge->destination) return false;
      if (matching[vertex] == edge->destination) found = true;
    }
    if (matching[vertex] == vertex) return false;
    if (matching[vertex] < graph->size) {
      if (matching[matching[vertex]] != vertex) return false;
      if (!found) return false;
    }
  }
  return true;
}

bool is_perfect_matching(const Graph *g, const unsigned *matching) {
  if (!g || (g->size > 0 && (!g->edges || !matching))) return false;
  if (g->size % 2 != 0) return false;
  for (unsigned v = 0; v < g->size; v++)
    if (matching[v] >= g->size || matching[v] == v || matching[matching[v]] != v || !has_directed_edge(g, v, matching[v]))
      return false;
  return true;
}

bool is_automorphism(const Graph *g, const unsigned *mapping) {
  if (!g || (g->size > 0 && (!g->edges || !mapping))) return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination >= g->size)
        return false;
  for (unsigned v = 0; v < g->size; v++)
    if (mapping[v] >= g->size)
      return false;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && mapping[u] == mapping[v])
        return false;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next) {
      unsigned m = count_matching_weighted_edges(g, v, e->destination, e->weight);
      unsigned n = count_matching_weighted_edges(g, mapping[v], mapping[e->destination], e->weight);
      if (m != n) return false;
    }
  return true;
}

bool is_self_complement(const Graph *g, const unsigned *mapping) {
  if (!is_simple_undirected(g)) return false;
  Graph *complement = create_complement(g);
  if (!complement) return false;
  bool result = is_isomorphism(g, complement, mapping);
  delete_graph(complement);
  return result;
}

bool isWalk(const Graph *g, const unsigned *sequence, unsigned length) {
  bool b = sequence || length < 2;
  for (unsigned i = 1; i < length && b; i++)
    b = b && has_directed_edge(g, sequence[i - 1], sequence[i]);
  return b;
}

bool is_path(const Graph *g, const unsigned *sequence, unsigned length) {
  if (!is_valid(g) || (length > 0 && !sequence) || !isWalk(g, sequence, length)) return false;
  if (length == 0) return true;
  bool visited[g->size] = {};
  for (unsigned i = 0; i < length; i++) {
    if (sequence[i] >= g->size || visited[sequence[i]]) return false;
    visited[sequence[i]] = true;
  }
  return true;
}

bool isHamiltonianPath(const Graph *g, const unsigned *sequence, unsigned length) {
  return g && length == g->size && is_path(g, sequence, length);
}

bool isDirectedTrail(const Graph *g, const unsigned *sequence, unsigned length) {
  Graph *g2 = copy_graph(g);
  bool valid = sequence || length < 2;
  for (unsigned i = 1; i < length && valid; i++)
    if (has_directed_edge(g2, sequence[i - 1], sequence[i]))
      delete_first_directed_edge(g2, sequence[i - 1], sequence[i]);
    else
      valid = false;
  delete_graph(g2);
  return valid;
}

bool isUndirectedTrail(const Graph *g, const unsigned *sequence, unsigned length) {
  Graph *copy = copy_graph(g);
  bool valid = sequence || length < 2;
  for (unsigned i = 1; i < length && valid; i++)
    if (has_undirected_edge(copy, sequence[i - 1], sequence[i]))
      delete_first_undirected_edge(copy, sequence[i - 1], sequence[i]);
    else
      valid = false;
  delete_graph(copy);
  return valid;
}

bool is_directed_eulerian_path(const Graph *g, const unsigned *sequence, unsigned length) {
  return isDirectedTrail(g, sequence, length) && length == count_directed_edges(g) + 1;
}

bool is_undirected_eulerian_path(const Graph *g, const unsigned *sequence, unsigned length) {
  return isUndirectedTrail(g, sequence, length) && length == count_undirected_edges(g) + 1;
}

bool isDirectedCycle(const Graph *g, const unsigned *sequence, unsigned length) {
  if (!g || g->size == 0 || !sequence || length == 0) return false;
  bool valid = true;
  for (unsigned i = 0; i < length && valid; i++)
    valid = valid && has_directed_edge(g, sequence[i], sequence[(i + 1) % length]);
  return valid;
}

bool is_simple_directed_cycle(const Graph *g, const unsigned sequence[], unsigned length) {
  if (length < 2 || !sequence || sequence[0] != sequence[length - 1]) return false;
  return is_path(g, sequence, length - 1);
}

bool is_simple_undirected_cycle(const Graph *g, const unsigned sequence[], unsigned length) {
  if (!is_undirected(g) || length < 4 || !sequence || sequence[0] != sequence[length - 1])
    return false;
  return is_path(g, sequence, length - 1);
}

bool is_hamiltonian_cycle(const Graph *g, const unsigned *sequence, unsigned length) {
  if (!is_valid(g) || !sequence || g->size == 0) return false;
  if (length == 0 || length - 1 != g->size) return false;
  if (sequence[0] != sequence[length - 1]) return false;
  if (is_undirected(g) && g->size < 3) return false;
  return isHamiltonianPath(g, sequence, length - 1) && has_directed_edge(g, sequence[length - 2], sequence[length - 1]);
}

bool isDirectedCircuit(const Graph *g, const unsigned *sequence, unsigned length) {
  if (!sequence || length == 0) return false;
  bool valid = true;
  Graph *copy = copy_graph(g);
  for (unsigned i = 0; i < length && valid; i++)
    if (has_directed_edge(copy, sequence[i], sequence[(i + 1) % length]))
      delete_first_directed_edge(copy, sequence[i], sequence[(i + 1) % length]);
    else
      valid = false;
  delete_graph(copy);
  return valid;
}

bool isUndirectedCircuit(const Graph *g, const unsigned *sequence, unsigned length) {
  if (!sequence || length == 0) return false;
  bool valid = true;
  Graph *copy = copy_graph(g);
  for (unsigned i = 0; i < length && valid; i++)
    if (has_undirected_edge(copy, sequence[i], sequence[(i + 1) % length]))
      delete_first_undirected_edge(copy, sequence[i], sequence[(i + 1) % length]);
    else
      valid = false;
  delete_graph(copy);
  return valid;
}

bool hasConstantWeights(const Graph *g, double weight) {
  if (!g || !g->edges) return true;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->weight != weight)
        return false;
  return true;
}

bool isDense(const Graph *g, double threshold) {
  return !g || count_directed_edges(g) >= threshold * g->size * (g->size - 1);
}

bool is_fractional_vertex_cover(const Graph *g, const double *cover) {
  if (!is_valid(g)) return false;
  if (g->size == 0) return true;
  if (!cover) return false;

  const double eps = 1e-9;
  for (unsigned v = 0; v < g->size; v++) {
    if (!(cover[v] >= -eps && cover[v] <= 1.0 + eps))
      return false;
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (!(cover[v] + cover[e->destination] >= 1.0 - eps))
        return false;
  }
  return true;
}

bool is_spanning_subgraph(const Graph *subgraph, const Graph *g) {
  if (!is_valid(subgraph) || !is_valid(g) || subgraph->size != g->size) return false;
  for (unsigned v = 0; v < subgraph->size; v++)
    for (Edge *e = subgraph->edges[v]; e; e = e->next) {
      unsigned m = count_matching_weighted_edges(subgraph, v, e->destination, e->weight);
      unsigned n = count_matching_weighted_edges(g, v, e->destination, e->weight);
      if (m > n) return false;
    }
  return true;
}

bool is_spanning_directed_tree(const Graph *tree, const Graph *g) {
  return is_directed_tree(tree) && is_spanning_subgraph(tree, g);
}

bool is_spanning_undirected_tree(const Graph *tree, const Graph *g) {
  return is_undirected_tree(tree) && is_spanning_subgraph(tree, g);
}

bool is_isomorphic(const Graph *g1, const Graph *g2) {
  if (!g1 || !g2) return false;
  if (g1->size == 0 && g2->size == 0) return true;
  unsigned *mapping = find_isomorphic_mapping(g1, g2);
  free(mapping);
  return mapping != nullptr;
}

bool has_subgraph(const Graph *subgraph, const Graph *g) {
  return count_subgraph_isomorphisms(subgraph, g) > 0;
}

bool has_induced_subgraph(const Graph *subgraph, const Graph *g) {
  return count_induced_subgraph_isomorphisms(subgraph, g) > 0;
}

bool is_isomorphism(const Graph *g1, const Graph *g2, const unsigned *mapping) {
  if (!is_valid(g1) || !is_valid(g2) || (g1->size > 0 && !mapping)) return false;
  if (g1->size != g2->size) return false;
  if (count_directed_edges(g1) != count_directed_edges(g2)) return false;
  for (unsigned v = 0; v < g1->size; v++)
    if (mapping[v] >= g1->size) return false;
  for (unsigned u = 0; u < g1->size; u++)
    for (unsigned v = 0; v < g1->size; v++)
      if (u != v && mapping[u] == mapping[v])
        return false;
  for (unsigned v = 0; v < g1->size; v++)
    for (Edge *e = g1->edges[v]; e; e = e->next) {
      unsigned m = count_matching_weighted_edges(g1, v, e->destination, e->weight);
      unsigned n = count_matching_weighted_edges(g2, mapping[v], mapping[e->destination], e->weight);
      if (m != n) return false;
    }
  return true;
}



[[nodiscard]] bool *graphCenter(const Graph *g) {
  if (!g || g->size == 0) return nullptr;
  double *eccentricity = malloc(g->size * sizeof(double));
  bool *center = calloc(g->size, sizeof(bool));
  if (!eccentricity || !center) {
    free(eccentricity);
    free(center);
    return nullptr;
  }
  double radius = INFINITY;
  for (unsigned v = 0; v < g->size; v++) {
    eccentricity[v] = calculateWeightedEccentricity(g, v);
    if (eccentricity[v] < radius) radius = eccentricity[v];
  }
  if (radius == INFINITY) {
    free(eccentricity);
    free(center);
    return nullptr;
  }
  for (unsigned v = 0; v < g->size; v++)
    if (eccentricity[v] == radius)
      center[v] = true;
  free(eccentricity);
  return center;
}

[[nodiscard]] bool *graphPeriphery(const Graph *g) {
  if (!g || g->size == 0) return nullptr;
  double *eccentricity = malloc(g->size * sizeof(double));
  bool *periphery = calloc(g->size, sizeof(bool));
  if (!eccentricity || !periphery) {
    free(eccentricity);
    free(periphery);
    return nullptr;
  }
  double diameter = -INFINITY;
  for (unsigned v = 0; v < g->size; v++) {
    eccentricity[v] = calculateWeightedEccentricity(g, v);
    if (eccentricity[v] != INFINITY && eccentricity[v] > diameter) diameter = eccentricity[v];
  }
  if (diameter == -INFINITY) {
    free(eccentricity);
    free(periphery);
    return nullptr;
  }
  for (unsigned v = 0; v < g->size; v++)
    if (eccentricity[v] == diameter)
      periphery[v] = true;
  free(eccentricity);
  return periphery;
}

[[nodiscard]] bool *find_articulation_points(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  bool *articulations = calloc(g->size, sizeof(bool));
  if (g->size == 0 || !articulations) return articulations;
  for (unsigned v = 0; v < g->size; v++)
    articulations[v] = isArticulationVertex(g, v);
  return articulations;
}

[[nodiscard]] bool *find_maximum_clique(const Graph *g) {
  return find_largest_vertex_subset(g, is_clique);
}

[[nodiscard]] bool *findApproximatedMaximumClique(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  bool *clique = calloc(g->size, sizeof(bool));
  if (!clique) return nullptr;
  bool adjacent[g->size][g->size] = {};
  unsigned degrees[g->size] = {};
  unsigned vertices[g->size];
  for (unsigned v = 0; v < g->size; v++) {
    vertices[v] = v;
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        degrees[v]++;
        adjacent[v][e->destination] = true;
      }
  }
  for (unsigned i = 0; i < g->size; i++)
    for (unsigned j = i + 1; j < g->size; j++)
      if (degrees[vertices[i]] < degrees[vertices[j]]) {
        unsigned temporary = vertices[i];
        vertices[i] = vertices[j];
        vertices[j] = temporary;
      }
  for (unsigned i = 0; i < g->size; i++) {
    bool can_add = true;
    for (unsigned v = 0; v < g->size; v++)
      if (clique[v] && (!adjacent[vertices[i]][v] || !adjacent[v][vertices[i]])) {
        can_add = false;
        break;
      }
    if (can_add) clique[vertices[i]] = true;
  }
  return clique;
}

[[nodiscard]] bool *get_isolated_vertices(const Graph *g) {
  if (!g) return nullptr;
  bool *isolated = calloc(g->size, sizeof(bool));
  if (!isolated) return nullptr;
  for (unsigned v = 0; v < g->size; v++) isolated[v] = is_isolated(g, v);
  return isolated;
}

[[nodiscard]] bool *get_sources(const Graph *g) {
  if (!g) return nullptr;
  bool *sources = calloc(g->size, sizeof(bool));
  if (g->size == 0 || !sources) return sources;
  for (unsigned v = 0; v < g->size; v++)
    sources[v] = is_source(g, v);
  return sources;
}

[[nodiscard]] bool *get_sinks(const Graph *g) {
  if (!g) return nullptr;
  bool *sinks = calloc(g->size, sizeof(bool));
  if (g->size == 0 || !sinks) return sinks;
  for (unsigned v = 0; v < g->size; v++)
    sinks[v] = is_sink(g, v);
  return sinks;
}

[[nodiscard]] bool *find_minimum_vertex_cover(const Graph *g) {
  return find_smallest_vertex_subset(g, isVertexCover);
}

[[nodiscard]] bool *findApproximatedMinimumVertexCover(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  bool *cover = calloc(g->size, sizeof(bool));
  if (!cover) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    if (!cover[v])
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination < g->size && !cover[e->destination]) {
          cover[v] = true;
          cover[e->destination] = true;
          break;
        }
  return cover;
}

[[nodiscard]] bool *getSelfLoops(const Graph *g) {
  if (!g) return nullptr;
  bool *loops = calloc(g->size, sizeof(bool));
  if (!loops) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination == v)
        loops[v] = true;
  return loops;
}

[[nodiscard]] bool *find_maximal_independent_set(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return nullptr;
  bool *in_set = calloc(g->size, sizeof(bool));
  if (!in_set) return nullptr;
  bool blocked[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    if (!blocked[v]) {
      in_set[v] = true;
      blocked[v] = true;
      for (Edge *e = g->edges[v]; e; e = e->next) blocked[e->destination] = true;
    }
  return in_set;
}

[[nodiscard]] bool *find_maximum_independent_set(const Graph *g) {
  return find_largest_vertex_subset(g, isIndependentSet);
}

[[nodiscard]] bool *find_feedback_vertex_set(const Graph *g) {
  return find_smallest_vertex_subset(g, is_feedback_vertex_set);
}

[[nodiscard]] bool *findVertexCut(const Graph *g) {
  if (!g || g->size <= 1) return nullptr;
  unsigned global = calculate_vertex_connectivity(g);
  if (global >= g->size - 1) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++) {
      if (u == v || has_directed_edge(g, u, v)) continue;
      unsigned local = calculate_local_vertex_connectivity(g, u, v);
      if (local == global) return get_local_vertex_cut(g, u, v);
    }
  return nullptr;
}

[[nodiscard]] bool *find_minimum_dominating_set(const Graph *g) {
  return find_smallest_vertex_subset(g, is_dominating_set);
}

[[nodiscard]] bool *find_total_dominating_set(const Graph *g) {
  return find_smallest_vertex_subset(g, is_total_dominating_set);
}

[[nodiscard]] bool *find_connected_dominating_set(const Graph *g) {
  return find_smallest_vertex_subset(g, is_connected_dominating);
}

[[nodiscard]] bool *find_resolving_set(const Graph *g) {
  return find_smallest_vertex_subset(g, is_resolving_set);
}

[[nodiscard]] bool *findCriticalNodesAttack(const Graph *g, unsigned k) {
  if (!g || !g->edges || k > g->size) return nullptr;
  bool *visited = malloc(g->size * sizeof(bool));
  unsigned *stack = malloc(g->size * sizeof(unsigned));
  bool *removed = calloc(g->size, sizeof(bool));
  if (!removed || !visited || !stack) {
    free(visited);
    free(stack);
    free(removed);
    return nullptr;
  }
  for (unsigned step = 0; step < k; step++) {
    unsigned best_node = 0;
    unsigned max_components = 0;
    bool found = false;
    for (unsigned u = 0; u < g->size; u++) {
      if (removed[u]) continue;
      removed[u] = true;
      for (unsigned v = 0; v < g->size; v++) visited[v] = false;
      unsigned components = 0;
      for (unsigned start = 0; start < g->size; start++) {
        if (removed[start] || visited[start]) continue;
        components++;
        unsigned top = 0;
        stack[top++] = start;
        visited[start] = true;
        while (top > 0)
          for (Edge *e = g->edges[stack[--top]]; e; e = e->next) {
            unsigned v = e->destination;
            if (v < g->size && !removed[v] && !visited[v]) {
              visited[v] = true;
              stack[top++] = v;
            }
          }
      }
      removed[u] = false;
      if (!found || components > max_components) {
        max_components = components;
        best_node = u;
        found = true;
      }
    }
    if (found) removed[best_node] = true;
  }
  free(visited);
  free(stack);
  return removed;
}

[[nodiscard]] bool *getInNeighbors(const Graph *g, unsigned v) {
  if (!g || !g->edges) return nullptr;
  bool *neighbors = calloc(g->size, sizeof(bool));
  if (!neighbors) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination == v)
        neighbors[u] = true;
  return neighbors;
}

[[nodiscard]] bool *getOutNeighbors(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return nullptr;
  bool *neighbors = calloc(g->size, sizeof(bool));
  if (!neighbors) return nullptr;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < g->size)
      neighbors[e->destination] = true;
  return neighbors;
}

[[nodiscard]] bool *getVerticesReachableFrom(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return nullptr;
  bool *reach = calloc(g->size, sizeof(bool));
  if (!reach) return nullptr;
  unsigned stack[g->size];
  unsigned top = 0;
  stack[top++] = v;
  reach[v] = true;
  while (top > 0)
    for (Edge *e = g->edges[stack[--top]]; e; e = e->next)
      if (e->destination < g->size && !reach[e->destination]) {
        reach[e->destination] = true;
        stack[top++] = e->destination;
      }
  return reach;
}

[[nodiscard]] bool *getVerticesThatCanReach(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return nullptr;
  bool *reach = calloc(g->size, sizeof(bool));
  if (!reach) return nullptr;
  unsigned stack[g->size];
  unsigned top = 0;
  stack[top++] = v;
  reach[v] = true;
  while (top > 0) {
    unsigned u = stack[--top];
    for (unsigned w = 0; w < g->size; w++)
      if (!reach[w])
        for (Edge *e = g->edges[w]; e; e = e->next)
          if (e->destination == u) {
            reach[w] = true;
            stack[top++] = w;
            break;
          }
  }
  return reach;
}

[[nodiscard]] bool *getCommonNeighbors(const Graph *g, unsigned u, unsigned v) {
  bool *s1 = getOutNeighbors(g, u);
  bool *s2 = getOutNeighbors(g, v);
  if (!g || !s1 || !s2) {
    free(s1);
    free(s2);
    return nullptr;
  }
  for (unsigned w = 0; w < g->size; w++) s1[w] = s1[w] && s2[w];
  free(s2);
  return s1;
}

[[nodiscard]] bool *get_local_vertex_cut(const Graph *g, unsigned u, unsigned v) {
  if (!is_valid(g) || u >= g->size || v >= g->size || u == v || has_directed_edge(g, u, v))
    return nullptr;

  bool *cut = malloc(g->size * sizeof(bool));
  if (!cut) return nullptr;

  for (unsigned k = 0; k <= g->size - 2; k++) {
    for (unsigned i = 0; i < g->size; i++) cut[i] = false;
    do {
      if (cut[u] || cut[v]) continue;
      unsigned count = 0;
      for (unsigned i = 0; i < g->size; i++) count += cut[i];
      if (count != k) continue;

      Graph *copy = copy_graph(g);
      for (unsigned i = g->size; i > 0; i--)
        if (cut[i - 1]) deleteVertex(copy, i - 1);

      unsigned nu = u, nv = v;
      for (unsigned i = 0; i < u; i++) nu -= cut[i];
      for (unsigned i = 0; i < v; i++) nv -= cut[i];

      bool disconnected = !has_path(copy, nu, nv);
      delete_graph(copy);
      if (disconnected) return cut;
    } while (next_subset(g->size, cut));
  }

  free(cut);
  return nullptr;
}

[[nodiscard]] bool *find_smallest_vertex_subset(const Graph *g, bool (*predicate)(const Graph *, const bool *)) {
  if (!is_valid(g) || !predicate || g->size == 0) return nullptr;
  bool *best = malloc(g->size * sizeof(bool));
  if (!best) return nullptr;

  bool current[g->size] = {};
  unsigned best_size = g->size + 1;

  do {
    unsigned size = count_subset_elements(g->size, current);
    if (size < best_size && predicate(g, current)) {
      best_size = size;
      for (unsigned v = 0; v < g->size; v++) best[v] = current[v];
    }
  } while (next_subset(g->size, current));

  if (best_size <= g->size) return best;
  free(best);
  return nullptr;
}

[[nodiscard]] bool *find_largest_vertex_subset(const Graph *g, bool (*predicate)(const Graph *, const bool *)) {
  if (!is_valid(g) || !predicate || g->size == 0) return nullptr;
  bool *best = malloc(g->size * sizeof(bool));
  if (!best) return nullptr;

  bool current[g->size] = {};
  unsigned best_size = 0;
  bool found = false;

  do {
    unsigned size = count_subset_elements(g->size, current);
    if ((!found || size > best_size) && predicate(g, current)) {
      best_size = size;
      found = true;
      for (unsigned v = 0; v < g->size; v++) best[v] = current[v];
    }
  } while (next_subset(g->size, current));

  if (found) return best;
  free(best);
  return nullptr;
}



[[nodiscard]] bool **create_adjacency_matrix(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  bool **adjacency = allocate_false_matrix(g->size, g->size);
  if (!adjacency) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      adjacency[v][e->destination] = true;
  return adjacency;
}

[[nodiscard]] bool **create_simple_adjacency_matrix(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  bool **adjacency = allocate_false_matrix(g->size, g->size);
  if (!adjacency) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (v != e->destination)
        adjacency[v][e->destination] = adjacency[e->destination][v] = true;
  return adjacency;
}

[[nodiscard]] bool **findEdgeCut(const Graph *g) {
  if (!g || !g->edges || g->size <= 1) return nullptr;
  unsigned minimum = UINT_MAX;
  unsigned source = 0;
  unsigned sink = 1;
  for (unsigned v = 1; v < g->size; v++) {
    unsigned flow = calculate_local_edge_connectivity(g, 0, v);
    if (flow < minimum) {
      minimum = flow;
      source = 0;
      sink = v;
    }
    flow = calculate_local_edge_connectivity(g, v, 0);
    if (flow < minimum) {
      minimum = flow;
      source = v;
      sink = 0;
    }
  }
  return find_local_edge_cut(g, source, sink);
}

[[nodiscard]] bool **find_local_edge_cut(const Graph *g, unsigned u, unsigned v) {
  if (!is_valid(g) || u >= g->size || v >= g->size || u == v) return nullptr;
  bool **cut = allocate_false_matrix(g->size, g->size);
  if (!cut) return nullptr;

  bool side[g->size] = {}, best_side[g->size] = {};
  unsigned min_cut = UINT_MAX;
  while (next_subset(g->size, side)) {
    if (!side[u] || side[v]) continue;
    unsigned edges = calculate_cut_size(g, side);
    if (edges < min_cut) {
      min_cut = edges;
      for (unsigned w = 0; w < g->size; w++) best_side[w] = side[w];
    }
  }

  for (unsigned w = 0; w < g->size; w++)
    if (best_side[w])
      for (Edge *e = g->edges[w]; e; e = e->next)
        if (!best_side[e->destination])
          cut[w][e->destination] = true;
  return cut;
}



static void find_roman_dominating_set_search(
  const Graph *g, unsigned v, char current[g->size], unsigned current_cost, char *best, unsigned *best_cost)
{
  if (current_cost >= *best_cost) return;
  if (v == g->size) {
    if (is_roman_dominating_set(g, current)) {
      *best_cost = current_cost;
      for (unsigned u = 0; u < g->size; u++) best[u] = current[u];
    }
    return;
  }
  current[v] = 0;
  find_roman_dominating_set_search(g, v + 1, current, current_cost, best, best_cost);
  current[v] = 1;
  find_roman_dominating_set_search(g, v + 1, current, current_cost + 1, best, best_cost);
  current[v] = 2;
  find_roman_dominating_set_search(g, v + 1, current, current_cost + 2, best, best_cost);
}

[[nodiscard]] char *find_roman_dominating_set(const Graph *g) {
  if (!g) return nullptr;
  char *best = calloc(g->size, sizeof(char));
  if (!best) return nullptr;
  char current[g->size] = {};
  unsigned best_cost = 2 * g->size + 1;
  find_roman_dominating_set_search(g, 0, current, 0, best, &best_cost);
  return best;
}

[[nodiscard]] char *graph_to_string(const Graph *g) {
  if (!g) return nullptr;
  unsigned map[g->size];
  for (unsigned v = 0; v < g->size; v++) map[v] = v;
  return mapped_graph_to_string(g, map);
}

static void graph_to_canonical_string_recursive(const Graph *g, unsigned *permutation, unsigned v, char **best) {
  if (v >= g->size) {
    char *current = mapped_graph_to_string(g, permutation);
    if (current && (!(*best) || strcmp(current, *best) < 0)) {
      free(*best);
      *best = current;
    } else {
      free(current);
    }
    return;
  }
  for (unsigned u = v; u < g->size; u++) {
    swap_unsigned(&permutation[v], &permutation[u]);
    graph_to_canonical_string_recursive(g, permutation, v + 1, best);
    swap_unsigned(&permutation[v], &permutation[u]);
  }
}

[[nodiscard]] char *graph_to_canonical_string(const Graph *g) {
  if (!g) return nullptr;
  unsigned permutation[g->size + 1];
  for (unsigned v = 0; v < g->size; v++) permutation[v] = v;
  char *canonical = nullptr;
  graph_to_canonical_string_recursive(g, permutation, 0, &canonical);
  return canonical;
}

[[nodiscard]] char *mapped_graph_to_string(const Graph *g, const unsigned *map) {
  typedef struct {
    unsigned mapped_source;
    unsigned mapped_dest;
    double weight;
  } MappedEdge;
  if (!g || (g->size > 0 && !g->edges) || !map) return nullptr;
  unsigned total_edges = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size && map[v] < g->size && map[e->destination] < g->size)
        total_edges++;
  MappedEdge edges[total_edges + 1];
  unsigned i = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        edges[i++] = (MappedEdge){
          .mapped_source = map[v],
          .mapped_dest = map[e->destination],
          .weight = e->weight
        };
  for (unsigned j = 0; j < total_edges; j++)
    for (unsigned k = j + 1; k < total_edges; k++) {
      bool swap_needed = false;
      if (edges[j].mapped_source != edges[k].mapped_source) {
        swap_needed = edges[j].mapped_source > edges[k].mapped_source;
      } else if (edges[j].mapped_dest != edges[k].mapped_dest) {
        swap_needed = edges[j].mapped_dest > edges[k].mapped_dest;
      } else {
        swap_needed = edges[j].weight > edges[k].weight;
      }
      if (swap_needed) {
        MappedEdge swap = edges[j];
        edges[j] = edges[k];
        edges[k] = swap;
      }
    }
  unsigned length = 3;
  for (unsigned j = 0; j < total_edges; j++) {
    const char *format = j == 0 ? "(%u, %u, %g)" : ", (%u, %u, %g)";
    length += snprintf(nullptr, 0, format, edges[j].mapped_source, edges[j].mapped_dest, edges[j].weight);
  }
  char *string = malloc(length);
  if (!string) return nullptr;
  char *cursor = string;
  cursor += sprintf(cursor, "{");
  for (unsigned j = 0; j < total_edges; j++) {
    const char *format = j == 0 ? "(%u, %u, %g)" : ", (%u, %u, %g)";
    cursor += sprintf(cursor, format, edges[j].mapped_source, edges[j].mapped_dest, edges[j].weight);
  }
  sprintf(cursor, "}");
  return string;
}



unsigned getSize(const Graph *g) {
  if (!g) return 0;
  return g->size;
}

unsigned count_directed_edges(const Graph *g) {
  if (!g || !g->edges) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      n++;
  return n;
}

unsigned count_undirected_edges(const Graph *g) {
  return count_directed_edges(g) / 2;
}

unsigned countSelfLoops(const Graph *g) {
  if (!g) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++) n += countSelfLoopsAtVertex(g, v);
  return n;
}

unsigned countTriangles(const Graph *g) {
  if (!is_valid(g)) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *d = g->edges[v]; d; d = d->next)
      if (d->destination != v)
        for (Edge *e = g->edges[d->destination]; e; e = e->next)
          if (e->destination != v && e->destination != d->destination)
            for (Edge *f = g->edges[e->destination]; f; f = f->next)
              if (f->destination == v)
                n++;
  return n;
}

unsigned count_sources(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  bool has_incoming[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        has_incoming[e->destination] = true;
  unsigned sources = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (!has_incoming[v])
      sources++;
  return sources;
}

unsigned count_sinks(const Graph *g) {
  if (!g || !g->edges) return 0;
  unsigned sinks = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (!g->edges[v])
      sinks++;
  return sinks;
}

unsigned count_source_leaves(const Graph *g) {
  if (!g) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (is_source_leaf(g, v))
      n++;
  return n;
}

unsigned count_sink_leaves(const Graph *g) {
  if (!g) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (is_sink_leaf(g, v))
      n++;
  return n;
}

unsigned countUndirectedLeaves(const Graph *g) {
  if (!g) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (get_out_degree(g, v) == 1)
      n++;
  return n;
}

unsigned count_parallel_edges(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0;
  unsigned count = 0;
  for (unsigned v = 0; v < g->size; v++) {
    bool seen[g->size] = {};
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (seen[e->destination])
        count++;
      else
        seen[e->destination] = true;
  }
  return count;
}

unsigned count_isolated_vertices(const Graph *g) {
  if (!g) return 0;
  unsigned count = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (is_isolated(g, v))
      count++;
  return count;
}

unsigned count_weakly_connected_components(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0;
  unsigned *components = get_weakly_connected_components(g);
  if (!components) return 0;
  unsigned count = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (components[v] == v)
      count++;
  free(components);
  return count;
}

unsigned count_strongly_connected_components(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0;
  unsigned *components = get_strongly_connected_components(g);
  if (!components) return 0;
  unsigned count = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (components[v] == v)
      count++;
  free(components);
  return count;
}

unsigned count_components(const Graph *g) {
  return count_weakly_connected_components(g);
}

unsigned calculate_maximum_component_size(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  Graph *ug = createUndirected(g);
  if (!ug) return 0;
  bool visited[g->size] = {};
  unsigned max_size = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (!visited[v]) {
      bool *component = getVerticesReachableFrom(ug, v);
      if (!component) {
        delete_graph(ug);
        return 0;
      }
      unsigned size = 0;
      for (unsigned u = 0; u < g->size; u++)
        if (component[u]) {
          visited[u] = true;
          size++;
        }
      free(component);
      if (size > max_size) max_size = size;
    }
  delete_graph(ug);
  return max_size;
}

unsigned getFirstActiveVertex(const Graph *g) {
  if (g && g->edges)
    for (unsigned v = 0; v < g->size; v++)
      if (g->edges[v])
        return v;
  return UINT_MAX;
}

unsigned calculate_wiener_index(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  unsigned **distances = calculate_all_pairs_unweighted_distances(g);
  if (!distances) return 0;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (distances[u][v] == UINT_MAX) {
        for (unsigned w = 0; w < g->size; w++) free(distances[w]);
        free(distances);
        return UINT_MAX;
      }
  unsigned sum = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      sum += distances[u][v];
  for (unsigned u = 0; u < g->size; u++) free(distances[u]);
  free(distances);
  return sum / 2;
}

unsigned calculate_wiener_polarity_index(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  unsigned **distances = calculate_all_pairs_unweighted_distances(g);
  if (!distances) return 0;
  unsigned pairs = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (distances[u][v] == 3)
        pairs++;
  for (unsigned u = 0; u < g->size; u++) free(distances[u]);
  free(distances);
  return pairs / 2;
}

static unsigned calculate_hosoya_index_recursive(const Graph *g, unsigned u, Edge *e, bool visited[g->size]) {
  if (!e) {
    if (u + 1 >= g->size) return 1;
    return calculate_hosoya_index_recursive(g, u + 1, g->edges[u + 1], visited);
  }
  unsigned total = calculate_hosoya_index_recursive(g, u, e->next, visited);
  if (u < e->destination && e->destination < g->size && !visited[u] && !visited[e->destination]) {
    visited[u] = visited[e->destination] = true;
    total += calculate_hosoya_index_recursive(g, u, e->next, visited);
    visited[u] = visited[e->destination] = false;
  }
  return total;
}

unsigned calculate_hosoya_index(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 1;
  bool visited[g->size] = {};
  return calculate_hosoya_index_recursive(g, 0, g->edges[0], visited);
}

unsigned countInvalidEdges(const Graph *g) {
  if (!g || !g->edges) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination >= g->size)
        n++;
  return n;
}

unsigned calculate_directed_unweighted_girth(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return UINT_MAX;
  unsigned minimum = UINT_MAX;
  for (unsigned start = 0; start < g->size; start++) {
    unsigned distances[g->size], queue[g->size], head = 0, tail = 0;
    for (unsigned v = 0; v < g->size; v++) distances[v] = UINT_MAX;
    distances[start] = 0;
    queue[tail++] = start;
    while (head < tail) {
      unsigned v = queue[head++];
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination == start)
          minimum = unsignedMinimum(minimum, distances[v] + 1);
        else if (distances[e->destination] == UINT_MAX) {
          distances[e->destination] = distances[v] + 1;
          queue[tail++] = e->destination;
        }
    }
  }
  return minimum;
}

unsigned calculate_undirected_unweighted_girth(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return UINT_MAX;
  unsigned minimum = UINT_MAX;
  for (unsigned start = 0; start < g->size; start++) {
    unsigned distances[g->size], parent[g->size], queue[g->size], head = 0, tail = 0;
    for (unsigned v = 0; v < g->size; v++) distances[v] = parent[v] = UINT_MAX;
    distances[start] = 0;
    queue[tail++] = start;
    while (head < tail) {
      unsigned v = queue[head++];
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (distances[e->destination] == UINT_MAX) {
          distances[e->destination] = distances[v] + 1;
          parent[e->destination] = v;
          queue[tail++] = e->destination;
        } else if (e->destination != parent[v]) {
          minimum = unsignedMinimum(minimum, distances[v] + distances[e->destination] + 1);
        }
    }
  }
  return minimum;
}

unsigned calculateUnweightedRadius(const Graph *g) {
  if (!g) return UINT_MAX;
  unsigned radius = UINT_MAX;
  for (unsigned v = 0; v < g->size; v++) {
    unsigned eccentricity = calculateUnweightedEccentricity(g, v);
    if (eccentricity < radius)
      radius = eccentricity;
  }
  return radius;
}

unsigned calculateUnweightedDiameter(const Graph *g) {
  if (!g) return 0;
  unsigned diameter = 0;
  for (unsigned v = 0; v < g->size; v++) {
    unsigned eccentricity = calculateUnweightedEccentricity(g, v);
    if (eccentricity > diameter)
      diameter = eccentricity;
  }
  return diameter;
}

unsigned count_spanning_trees(const Graph *g) {
  if (!is_valid(g)) return 0;
  unsigned n = g->size;
  if (n <= 1) return n;

  Graph *unweighted = createUnweighted(g);
  if (!unweighted) return 0;

  double L[n][n];
  fill_laplacian_matrix(unweighted, n, L);
  delete_graph(unweighted);

  unsigned m = n - 1;
  double minor[m][m];
  for (unsigned u = 0; u < m; u++)
    for (unsigned v = 0; v < m; v++)
      minor[u][v] = L[u][v];

  return (unsigned)round(calculate_determinant(m, minor));
}

unsigned calculate_chromatic_number(const Graph *g) {
  if (!g || g->size == 0) return 0;
  unsigned *coloring = find_optimal_vertex_coloring(g);
  if (!coloring) return 0;
  unsigned maximum = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (coloring[v] >= maximum)
      maximum = coloring[v];
  free(coloring);
  return maximum + 1;
}

unsigned calculate_chromatic_index(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0;
  unsigned total_edges = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (v < e->destination)
        total_edges++;
  if (total_edges == 0) return 0;

  unsigned *coloring = find_optimal_edge_coloring(g);
  if (!coloring) return 0;

  unsigned maximum = 0;
  for (unsigned i = 0; i < total_edges; i++)
    if (coloring[i] > maximum)
      maximum = coloring[i];
  free(coloring);
  return maximum + 1;
}

unsigned calculate_star_chromatic_number(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0;
  unsigned *coloring = find_minimum_vertex_coloring(g, is_star_coloring);
  if (!coloring) return 0;
  unsigned max_color = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (coloring[v] > max_color)
      max_color = coloring[v];
  free(coloring);
  return max_color + 1;
}

unsigned calculate_acyclic_chromatic_number(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0;
  unsigned *coloring = find_minimum_vertex_coloring(g, is_acyclic_coloring);
  if (!coloring) return 0;
  unsigned max_color = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (coloring[v] > max_color) max_color = coloring[v];
  free(coloring);
  return max_color + 1;
}

static bool can_list_color_rec(const Graph *g, unsigned k, unsigned lists[g->size][k], unsigned coloring[g->size], unsigned v) {
  if (v == g->size) return true;
  for (unsigned i = 0; i < k; i++) {
    unsigned c = lists[v][i];
    bool conflict = false;
    for (unsigned u = 0; u < g->size && !conflict; u++)
      if ((has_directed_edge(g, u, v) || has_directed_edge(g, v, u)) && u < v && coloring[u] == c)
        conflict = true;
    if (!conflict) {
      coloring[v] = c;
      if (can_list_color_rec(g, k, lists, coloring, v + 1)) return true;
    }
  }
  return false;
}

static bool is_k_choosable_rec(const Graph *g, unsigned k, unsigned pool_size, unsigned lists[g->size][k], unsigned v, unsigned slot) {
  if (v == g->size) {
    unsigned coloring[g->size];
    return can_list_color_rec(g, k, lists, coloring, 0);
  }
  unsigned start = slot == 0 ? 0 : lists[v][slot - 1] + 1;
  for (unsigned c = start; c + (k - slot) <= pool_size; c++) {
    lists[v][slot] = c;
    unsigned next_v = slot + 1 == k ? v + 1 : v;
    unsigned next_slot = slot + 1 == k ? 0 : slot + 1;
    if (!is_k_choosable_rec(g, k, pool_size, lists, next_v, next_slot))
      return false;
  }
  return true;
}

unsigned calculate_list_chromatic_number(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0;
  if (has_self_loops(g)) return UINT_MAX;

  for (unsigned k = calculate_chromatic_number(g); k < g->size; k++) {
    unsigned lists[g->size][k];
    if (is_k_choosable_rec(g, k, g->size * k, lists, 0, 0))
      return k;
  }

  return g->size;
}

unsigned calculate_clique_number(const Graph *g) {
  if (!g) return 0;
  bool *clique = find_maximum_clique(g);
  if (!clique) return 0;
  unsigned size = count_subset_elements(g->size, clique);
  free(clique);
  return size;
}

static unsigned calculateTreewidthRecursive(const Graph *g, bool adjacent[g->size][g->size], bool eliminated[g->size], unsigned remaining) {
  if (remaining == 0) return 0;
  unsigned minimum = UINT_MAX;
  bool backup[g->size][g->size];
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      backup[u][v] = adjacent[u][v];
  for (unsigned u = 0; u < g->size; u++) {
    if (eliminated[u]) continue;
    unsigned degree = 0;
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && !eliminated[v] && adjacent[u][v])
        degree++;
    if (degree >= minimum) continue;
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && !eliminated[v] && adjacent[u][v])
        for (unsigned w = 0; w < g->size; w++)
          if (u != w && v != w && !eliminated[w] && adjacent[u][w]) {
            adjacent[v][w] = true;
            adjacent[w][v] = true;
          }
    eliminated[u] = true;
    unsigned maximum = calculateTreewidthRecursive(g, adjacent, eliminated, remaining - 1);
    eliminated[u] = false;
    if (degree > maximum) maximum = degree;
    if (maximum < minimum) minimum = maximum;
    for (unsigned v = 0; v < g->size; v++)
      for (unsigned w = 0; w < g->size; w++)
        adjacent[v][w] = backup[v][w];
  }
  return minimum;
}

unsigned calculateTreewidth(const Graph *g) {
  if (!g || !g->edges || g->size <= 1) return 0;
  bool adjacent[g->size][g->size] = {};
  bool eliminated[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        adjacent[v][e->destination] = true;
        adjacent[e->destination][v] = true;
      }
  return calculateTreewidthRecursive(g, adjacent, eliminated, g->size);
}

static void calculateDirectedEdgeConnectivityRecursive(
  const Graph *g, Graph *copy, unsigned v, const Edge *e, unsigned current, unsigned *minimum)
{
  if (current >= *minimum) return;
  if (count_strongly_connected_components(copy) >= 2) {
    *minimum = current;
    return;
  }
  if (!e) {
    if (v + 1 < g->size) calculateDirectedEdgeConnectivityRecursive(g, copy, v + 1, g->edges[v + 1], current, minimum);
    return;
  }
  calculateDirectedEdgeConnectivityRecursive(g, copy, v, e->next, current, minimum);
  delete_first_directed_edge(copy, v, e->destination);
  calculateDirectedEdgeConnectivityRecursive(g, copy, v, e->next, current + 1, minimum);
  add_directed_edge(copy, v, e->destination);
}

unsigned calculateDirectedEdgeConnectivity(const Graph *g) {
  if (!g || g->size <= 1) return 0;
  Graph *copy = copy_graph(g);
  if (!copy) return UINT_MAX;
  unsigned minimum = UINT_MAX;
  calculateDirectedEdgeConnectivityRecursive(g, copy, 0, g->edges[0], 0, &minimum);
  delete_graph(copy);
  return minimum;
}

unsigned calculateDegeneracy(const Graph *g) {
  if (!g || g->size == 0) return 0;
  unsigned *core = calculate_core_decomposition(g);
  if (!core) return 0;
  unsigned degeneracy = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (core[v] > degeneracy)
      degeneracy = core[v];
  free(core);
  return degeneracy;
}

unsigned calculate_vertex_connectivity(const Graph *g) {
  if (!is_valid(g) || g->size <= 1) return 0;

  bool *cut = find_smallest_vertex_subset(g, is_vertex_cut);
  if (!cut) return g->size - 1;

  unsigned k = count_subset_elements(g->size, cut);
  free(cut);
  return k;
}

unsigned calculate_edge_connectivity(const Graph *g) {
  if (!g || g->size <= 1) return 0;
  unsigned minimum = UINT_MAX;
  for (unsigned v = 1; v < g->size; v++) {
    minimum = unsignedMinimum(minimum, calculate_local_edge_connectivity(g, 0, v));
    minimum = unsignedMinimum(minimum, calculate_local_edge_connectivity(g, v, 0));
  }
  return minimum;
}

unsigned count_automorphisms(const Graph *g) {
  if (!is_valid(g)) return 0;
  if (g->size <= 1) return 1;
  unsigned p[g->size], count = 0;
  for (unsigned v = 0; v < g->size; v++) p[v] = v;
  do {
    if (is_automorphism(g, p)) count++;
  } while (next_permutation(g->size, p));
  return count;
}

unsigned calculate_vertex_frustration_number(const Graph *g) {
    if (g->size == 0) return 0;

    bool *max_bipartite = find_largest_vertex_subset(g, is_bipartite_vertex_subset);
    unsigned max_bipartite_size = count_subset_elements(g->size, max_bipartite);
    free(max_bipartite);

    return g->size - max_bipartite_size;
}

unsigned calculate_edge_frustration_number(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  bool set[g->size] = {};
  unsigned min_frustrated = UINT_MAX;
  do {
    unsigned frustrated = 0;
    for (unsigned u = 0; u < g->size; u++)
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (u <= e->destination && e->destination < g->size) {
          bool same = (set[u] == set[e->destination]);
          if ((e->weight < 0 && !same) || (e->weight >= 0 && same)) frustrated++;
        }
    if (frustrated < min_frustrated) min_frustrated = frustrated;
  } while (next_subset(g->size, set));
  return min_frustrated;
}

unsigned calculate_independence_number(const Graph *g) {
  bool *set = find_maximum_independent_set(g);
  if (!set) return 0;
  unsigned n = count_subset_elements(g->size, set);
  free(set);
  return n;
}

unsigned calculate_dominating_number(const Graph *g) {
  if (!g || g->size == 0) return 0;
  bool *set = find_minimum_dominating_set(g);
  if (!set) return 0;
  unsigned count = 0;
  for (unsigned u = 0; u < g->size; u++)
    if (set[u])
      count++;
  free(set);
  return count;
}

unsigned calculate_vertex_cover_number(const Graph *g) {
  if (!g || g->size == 0) return 0;
  bool *cover = find_minimum_vertex_cover(g);
  if (!cover) return 0;
  unsigned count = 0;
  for (unsigned u = 0; u < g->size; u++)
    if (cover[u])
      count++;
  free(cover);
  return count;
}

unsigned calculate_pathwidth(const Graph *g) {
  if (!g || g->size <= 1 || !g->edges) return 0;
  unsigned p[g->size], best = UINT_MAX;
  for (unsigned v = 0; v < g->size; v++) p[v] = v;
  do {
    best = unsignedMinimum(best, calculate_layout_pathwidth(g, p));
  } while (next_permutation(g->size, p));
  return best;
}

unsigned calculateCliqueWidth(const Graph *g) {
  if (!g || !g->edges) return 0;
  if (g->size <= 2) return g->size;
  bool target[g->size][g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        target[v][e->destination] = true;
  unsigned max_ops = 3 * g->size;
  for (unsigned k = 2; k < g->size; k++) {
    unsigned op[max_ops] = {};
    unsigned p1[max_ops] = {};
    unsigned p2[max_ops] = {};
    bool more = true;
    while (more) {
      bool current[g->size][g->size] = {};
      unsigned label[g->size] = {};
      bool stack_members[g->size][g->size] = {};
      unsigned stack_top = 0;
      unsigned vertices_used = 0;
      bool valid = true;
      for (unsigned s = 0; s < max_ops && valid; s++) {
        if (op[s] == 0) {
          if (vertices_used >= g->size || stack_top >= g->size) { valid = false; break; }
          unsigned v = vertices_used++;
          stack_members[stack_top][v] = true;
          label[v] = p1[s] % k;
          stack_top++;
        }
        else if (op[s] == 1) {
          if (stack_top == 0 || p1[s] % k == p2[s] % k) { valid = false; break; }
          unsigned i = p1[s] % k, j = p2[s] % k;
          for (unsigned u = 0; u < g->size; u++)
            if (stack_members[stack_top - 1][u] && label[u] == i)
              for (unsigned v = 0; v < g->size; v++)
                if (stack_members[stack_top - 1][v] && label[v] == j)
                  current[u][v] = current[v][u] = true;
        }
        else if (op[s] == 2) {
          if (stack_top == 0 || p1[s] % k == p2[s] % k) { valid = false; break; }
          unsigned i = p1[s] % k, j = p2[s] % k;
          for (unsigned u = 0; u < g->size; u++)
            if (stack_members[stack_top - 1][u] && label[u] == i)
              label[u] = j;
        }
        else if (op[s] == 3) {
          if (stack_top < 2) { valid = false; break; }
          for (unsigned u = 0; u < g->size; u++) {
            if (stack_members[stack_top - 1][u]) {
              stack_members[stack_top - 2][u] = true;
              stack_members[stack_top - 1][u] = false;
            }
          }
          stack_top--;
        }
      }
      if (valid && vertices_used == g->size && stack_top == 1) {
        bool match = true;
        for (unsigned u = 0; u < g->size && match; u++)
          for (unsigned v = 0; v < g->size && match; v++)
            if (current[u][v] != target[u][v])
              match = false;
        if (match) return k;
      }
      unsigned s = 0;
      while (s < max_ops) {
        if (++p2[s] < k) break;
        p2[s] = 0;
        if (++p1[s] < (g->size > k ? g->size : k)) break;
        p1[s] = 0;
        if (++op[s] < 4) break;
        op[s] = 0;
        s++;
      }
      if (s == max_ops) more = false;
    }
  }
  return g->size;
}

static unsigned calculate_carving_width_recursive(
  const Graph *g, unsigned v, const bool *s1, bool *s2, bool *s3, unsigned c1, unsigned c2, unsigned c3)
{
  if (c1 < 2) return 0;
  if (v >= g->size) {
    if (c2 == 0 || c3 == 0) return -1U;
    bool s4[g->size] = {}, s5[g->size] = {};
    unsigned w1 = calculate_carving_width_recursive(g, 0, s2, s4, s5, c2, 0, 0);
    unsigned w2 = calculate_carving_width_recursive(g, 0, s3, s4, s5, c3, 0, 0);
    unsigned w3 = calculate_cut_size(g, s2);
    unsigned w4 = calculate_cut_size(g, s3);
    unsigned max = w1 > w2 ? w1 : w2;
    if (w3 > max) max = w3;
    if (w4 > max) max = w4;
    return max;
  }
  if (!s1[v]) return calculate_carving_width_recursive(g, v + 1, s1, s2, s3, c1, c2, c3);
  s2[v] = true;
  unsigned w1 = calculate_carving_width_recursive(g, v + 1, s1, s2, s3, c1, c2 + 1, c3);
  s2[v] = false;
  s3[v] = true;
  unsigned w2 = calculate_carving_width_recursive(g, v + 1, s1, s2, s3, c1, c2, c3 + 1);
  s3[v] = false;
  return w1 < w2 ? w1 : w2;
}

unsigned calculate_carving_width(const Graph *g) {
  if (!g || g->size < 2) return 0;
  bool s1[g->size], s2[g->size] = {}, s3[g->size] = {};
  for (unsigned v = 0; v < g->size; v++) s1[v] = true;
  return calculate_carving_width_recursive(g, 0, s1, s2, s3, g->size, 0, 0);
}

unsigned calculate_cutwidth(const Graph *g) {
  if (!g || g->size <= 1) return 0;
  unsigned n = g->size, cutwidth = UINT_MAX;
  unsigned order[n];
  for (unsigned v = 0; v < n; v++) order[v] = v;
  do {
    bool prefix[n] = {};
    unsigned max_cut = 0;
    for (unsigned v = 0; v < n - 1; v++) {
      prefix[order[v]] = true;
      unsigned cut = calculate_cut_size(g, prefix);
      if (cut > max_cut) max_cut = cut;
    }
    if (max_cut < cutwidth) cutwidth = max_cut;
  } while (next_permutation(n, order));
  return cutwidth;
}

unsigned calculate_feedback_vertex_set_number(const Graph *g) {
  if (!g || g->size == 0) return 0;
  bool *fvs = find_feedback_vertex_set(g);
  if (!fvs) return 0;
  unsigned count = count_subset_elements(g->size, fvs);
  free(fvs);
  return count;
}

unsigned calculate_feedback_arc_set_number(const Graph *g) {
  Graph *fas = find_feedback_arc_set(g);
  if (!fas) return 0;
  unsigned count = count_directed_edges(fas);
  delete_graph(fas);
  return count;
}

unsigned find_source(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return -1;
  bool target[g->size] = {};
  for (unsigned vertex = 0; vertex < g->size; vertex++)
    for (Edge *edge = g->edges[vertex]; edge; edge = edge->next)
      if (edge->destination < g->size)
        target[edge->destination] = true;
  for (unsigned vertex = 0; vertex < g->size; vertex++)
    if (!target[vertex])
      return vertex;
  return UINT_MAX;
}

unsigned find_sink(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return -1;
  for (unsigned vertex = 0; vertex < g->size; vertex++)
    if (!g->edges[vertex])
      return vertex;
  return UINT_MAX;
}

unsigned calculate_graph_integrity(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  bool kept[g->size] = {};
  unsigned minimum = g->size;
  do {
    Graph *sub = create_induced_subgraph(g, kept);
    if (!sub) continue;
    unsigned score = g->size - count_subset_elements(g->size, kept) + calculate_maximum_component_size(sub);
    delete_graph(sub);
    if (score < minimum) minimum = score;
  } while (next_subset(g->size, kept));
  return minimum;
}

unsigned calculate_cycle_rank(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  return count_directed_edges(g) + count_strongly_connected_components(g) - g->size;
}

unsigned count_simple_cycles(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0;
  unsigned count = 0;
  for (unsigned k = 1; k <= g->size; k++) {
    unsigned p[g->size];
    for (unsigned v = 0; v < g->size; v++) p[v] = v;
    do {
      bool canonical = true;
      for (unsigned i = 1; i < k; i++)
        if (p[i] < p[0])
          canonical = false;
      for (unsigned i = k; i + 1 < g->size; i++)
        if (p[i] > p[i + 1])
          canonical = false;
      for (unsigned i = 0; i < k && canonical; i++)
        if (!has_directed_edge(g, p[i], p[(i + 1) % k]))
          canonical = false;
      if (canonical) count++;
    } while (next_permutation(g->size, p));
  }
  return is_undirected(g) ? count / 2 : count;
}

static bool can_cover_with_interval_graphs(
  Graph *factors[], unsigned k, const unsigned non_u[], const unsigned non_v[], unsigned non_count, unsigned idx)
{
  if (idx == non_count) {
    for (unsigned d = 0; d < k; d++)
      if (!is_interval_graph(factors[d]))
        return false;
    return true;
  }

  // Subset of {0 .. k - 1} indicating which interval supergraphs include non-edge idx.
  // At least one factor must exclude it so the intersection equals G.
  bool include[k] = {};
  do {
    bool all_included = true;
    for (unsigned d = 0; d < k; d++)
      if (!include[d]) {
        all_included = false;
        break;
      }
    if (all_included) continue;

    for (unsigned d = 0; d < k; d++)
      if (include[d])
        add_undirected_edge(factors[d], non_u[idx], non_v[idx]);

    bool ok = can_cover_with_interval_graphs(factors, k, non_u, non_v, non_count, idx + 1);

    for (unsigned d = 0; d < k; d++)
      if (include[d])
        delete_first_undirected_edge(factors[d], non_u[idx], non_v[idx]);

    if (ok) return true;
  } while (next_subset(k, include));

  return false;
}

unsigned calculate_boxicity(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g)) return 0;
  if (has_self_loops(g) || has_parallel_edges(g)) return 0;
  if (g->size <= 1 || isComplete(g)) return 0;

  unsigned n = g->size;
  unsigned non_u[n * n];
  unsigned non_v[n * n];
  unsigned non_count = 0;
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = u + 1; v < n; v++)
      if (!has_directed_edge(g, u, v)) {
        non_u[non_count] = u;
        non_v[non_count] = v;
        non_count++;
      }

  // Roberts' theorem: boxicity(G) <= floor(n / 2) for all n >= 2
  unsigned max_k = n / 2;
  for (unsigned k = 1; k < max_k; k++) {
    Graph *factors[k];
    for (unsigned d = 0; d < k; d++) {
      factors[d] = copy_graph(g);
      if (!factors[d]) {
        for (unsigned prev = 0; prev < d; prev++) delete_graph(factors[prev]);
        return 0;
      }
    }

    bool found = can_cover_with_interval_graphs(factors, k, non_u, non_v, non_count, 0);
    for (unsigned d = 0; d < k; d++) delete_graph(factors[d]);
    if (found) return k;
  }

  return max_k;
}

static bool can_domatic_partition_rec(
    const Graph *g, unsigned k, unsigned v, unsigned max_used, unsigned part[g->size]) {
  if (v == g->size) {
    bool set[g->size];
    for (unsigned p = 0; p < k; p++) {
      for (unsigned u = 0; u < g->size; u++) set[u] = (part[u] == p);
      if (!is_dominating_set(g, set)) return false;
    }
    return true;
  }

  unsigned limit = max_used + 1 < k ? max_used + 1 : k - 1;
  for (unsigned c = 0; c <= limit; c++) {
    part[v] = c;
    if (can_domatic_partition_rec(g, k, v + 1, c > max_used ? c : max_used, part))
      return true;
  }
  return false;
}

unsigned calculate_domatic_number(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g) || g->size == 0) return 0;

  unsigned max_k = unsignedMinimum(g->size, get_minimum_degree(g) / 2 + 1);
  unsigned part[g->size];
  part[0] = 0;

  for (unsigned k = max_k; k >= 2; k--)
    if (can_domatic_partition_rec(g, k, 1, 0, part))
      return k;

  return 1;
}

unsigned calculate_odd_girth(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g) || g->size == 0) return UINT_MAX;
  unsigned n = g->size;
  unsigned best = UINT_MAX;

  for (unsigned start = 0; start < n; start++) {
    unsigned dist[2 * n];
    unsigned queue[2 * n];
    for (unsigned i = 0; i < 2 * n; i++) dist[i] = UINT_MAX;

    unsigned head = 0, tail = 0;
    dist[start * 2] = 0;
    queue[tail++] = start * 2;

    while (head < tail) {
      unsigned state = queue[head++];
      unsigned u = state / 2;
      unsigned parity = state % 2;

      for (Edge *e = g->edges[u]; e; e = e->next) {
        unsigned v = e->destination;
        if (v >= n) continue;
        unsigned next_state = v * 2 + (1 - parity);
        if (dist[next_state] == UINT_MAX) {
          dist[next_state] = dist[state] + 1;
          queue[tail++] = next_state;
        }
      }
    }
    if (dist[start * 2 + 1] < best)
      best = dist[start * 2 + 1];
  }
  return best;
}

unsigned calculate_arboricity(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g) || g->size < 2) return 0;
  unsigned n = g->size;
  unsigned max_arboricity = 0;

  bool subset[n] = {};
  while (next_subset(n, subset)) {
    unsigned v_count = count_subset_elements(n, subset);
    if (v_count < 2) continue;

    unsigned e_count = 0;
    for (unsigned u = 0; u < n; u++)
      if (subset[u])
        for (Edge *e = g->edges[u]; e; e = e->next)
          if (e->destination < n && u <= e->destination && subset[e->destination])
            e_count++;

    unsigned needed = (e_count + (v_count - 2)) / (v_count - 1);
    if (needed > max_arboricity)
      max_arboricity = needed;
  }
  return max_arboricity;
}

unsigned count_bridges(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g))
    return 0;

  Graph *bridges = find_undirected_bridges(g);
  if (!bridges)
    return 0;

  unsigned count = count_undirected_edges(bridges);
  delete_graph(bridges);
  return count;
}

unsigned calculate_matching_number(const Graph *g) {
  if (!is_valid(g) || g->size < 2) return 0;
  unsigned *matching = find_maximum_unweighted_matching(g);
  if (!matching) return 0;
  unsigned count = count_matched_edges(g->size, matching);
  free(matching);
  return count;
}

unsigned calculate_edge_cover_number(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g) || g->size == 0 || has_isolated_vertices(g))
    return 0;
  return g->size - calculate_matching_number(g);
}

unsigned calculate_graph_bandwidth(const Graph *g) {
  if (!is_valid(g) || g->size <= 1) return 0;

  unsigned p[g->size];
  for (unsigned v = 0; v < g->size; v++) p[v] = v;

  unsigned best = UINT_MAX;
  do {
    best = unsignedMinimum(best, calculate_bandwidth(g, p));
  } while (next_permutation(g->size, p));

  return best;
}

unsigned calculate_circumference(const Graph *g) {
  if (!is_valid(g) || g->size < 3) return 0;
  bool visited[g->size] = {};
  for (unsigned k = g->size; k >= 3; k--)
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        if (u != v && has_directed_edge(g, v, u) && has_path_of_length(g, u, v, k - 1, visited))
          return k;
  return 0;
}

unsigned calculate_hadwiger_number(const Graph *g) {
  if (!is_valid(g)) return 0;
  if (g->size == 0) return 0;
  Graph *u = createUndirected(g);
  if (!u) return 0;
  unsigned result = 1;
  unsigned part[u->size];
  for (unsigned k = u->size; k >= 2; k--) {
    part[0] = 0;
    if (has_clique_minor_rec(u, k, 1, 0, part)) {
      result = k;
      break;
    }
  }
  delete_graph(u);
  return result;
}

static unsigned twin_width_rec(unsigned k, const bool black[k][k], const bool red[k][k]) {
  if (k <= 1) return 0;

  unsigned best = k;
  for (unsigned a = 0; a < k; a++) {
    for (unsigned b = a + 1; b < k; b++) {
      bool next_black[k - 1][k - 1];
      bool next_red[k - 1][k - 1];

      unsigned map[k];
      unsigned idx = 1;
      for (unsigned v = 0; v < k; v++) {
        if (v == a || v == b) map[v] = 0;
        else map[v] = idx++;
      }

      for (unsigned i = 0; i < k - 1; i++)
        for (unsigned j = 0; j < k - 1; j++) {
          next_black[i][j] = false;
          next_red[i][j] = false;
        }

      for (unsigned u = 0; u < k; u++) {
        if (u == a || u == b) continue;
        unsigned mu = map[u];
        bool same_black = (black[a][u] == black[b][u]) && !red[a][u] && !red[b][u];
        if (same_black) {
          next_black[0][mu] = next_black[mu][0] = black[a][u];
        } else {
          next_red[0][mu] = next_red[mu][0] = true;
        }
      }

      for (unsigned u = 0; u < k; u++) {
        if (u == a || u == b) continue;
        for (unsigned v = u + 1; v < k; v++) {
          if (v == a || v == b) continue;
          unsigned mu = map[u], mv = map[v];
          next_black[mu][mv] = next_black[mv][mu] = black[u][v];
          next_red[mu][mv] = next_red[mv][mu] = red[u][v];
        }
      }

      unsigned max_red_deg = 0;
      for (unsigned i = 0; i < k - 1; i++) {
        unsigned deg = 0;
        for (unsigned j = 0; j < k - 1; j++)
          if (next_red[i][j]) deg++;
        if (deg > max_red_deg) max_red_deg = deg;
      }

      if (max_red_deg < best) {
        unsigned sub = twin_width_rec(k - 1, next_black, next_red);
        unsigned width = max_red_deg > sub ? max_red_deg : sub;
        if (width < best) best = width;
      }
    }
  }
  return best;
}

unsigned calculate_twin_width(const Graph *g) {
  if (!is_valid(g) || g->size <= 1) return 0;
  unsigned n = g->size;
  bool black[n][n];
  bool red[n][n];

  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++) {
      black[u][v] = (u != v) && has_undirected_edge(g, u, v);
      red[u][v] = false;
    }

  return twin_width_rec(n, black, red);
}

unsigned get_minimum_degree(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0;
  unsigned min_deg = getDegree(g, 0);
  for (unsigned v = 1; v < g->size; v++) {
    unsigned deg = getDegree(g, v);
    if (deg < min_deg) min_deg = deg;
  }
  return min_deg;
}

unsigned get_maximum_degree(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0;
  unsigned max_deg = getDegree(g, 0);
  for (unsigned v = 1; v < g->size; v++) {
    unsigned deg = getDegree(g, v);
    if (deg > max_deg) max_deg = deg;
  }
  return max_deg;
}

unsigned calculate_independent_domination_number(const Graph *g) {
    if (g->size == 0) return 0;

    bool *min_set = find_smallest_vertex_subset(g, is_independent_dominating);
    unsigned result = count_subset_elements(g->size, min_set);
    free(min_set);
    return result;
}

unsigned calculate_szeged_index(const Graph *g) {
    if (g->size == 0) return 0;

    unsigned n = g->size;
    unsigned **dist = calculate_all_pairs_unweighted_distances(g);
    unsigned szeged = 0;

    for (unsigned u = 0; u < n; u++) {
        for (unsigned v = u + 1; v < n; v++) {
            if (!has_undirected_edge(g, u, v)) continue;

            unsigned nu = 0;
            unsigned nv = 0;
            for (unsigned w = 0; w < n; w++) {
                if (dist[w][u] < dist[w][v]) {
                    nu++;
                } else if (dist[w][v] < dist[w][u]) {
                    nv++;
                }
            }
            szeged += nu * nv;
        }
    }

    free_unsigned_matrix(n, dist);
    return szeged;
}

unsigned calculate_padmakar_ivan_index(const Graph *g) {
    if (g->size == 0) return 0;

    unsigned n = g->size;
    unsigned **dist = calculate_all_pairs_unweighted_distances(g);
    unsigned pi_index = 0;

    for (unsigned u = 0; u < n; u++) {
        for (unsigned v = u + 1; v < n; v++) {
            if (!has_undirected_edge(g, u, v)) continue;

            unsigned nu = 0;
            unsigned nv = 0;
            for (unsigned w = 0; w < n; w++) {
                if (dist[w][u] < dist[w][v]) {
                    nu++;
                } else if (dist[w][v] < dist[w][u]) {
                    nv++;
                }
            }
            pi_index += nu + nv;
        }
    }

    free_unsigned_matrix(n, dist);
    return pi_index;
}



unsigned countSelfLoopsAtVertex(const Graph *g, unsigned v) {
  return count_matching_edges(g, v, v);
}

unsigned get_out_degree(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return 0;
  unsigned n = 0;
  for (Edge *e = g->edges[v]; e; e = e->next) n++;
  return n;
}

unsigned getInDegree(const Graph *g, unsigned v) {
  if (!g) return 0;
  unsigned n = 0;
  for (unsigned u = 0; u < g->size; u++) n += count_matching_edges(g, u, v);
  return n;
}

unsigned getDegree(const Graph *g, unsigned v) {
  return getInDegree(g, v) + get_out_degree(g, v) - countSelfLoopsAtVertex(g, v);
}

unsigned calculateUnweightedEccentricity(const Graph *g, unsigned v) {
  if (!g || v >= g->size) return 0;
  unsigned *distance = calculateUnweightedDistances(g, v);
  if (!distance) return 0;
  unsigned eccentricity = 0;
  for (unsigned u = 0; u < g->size; u++)
    if (distance[u] > eccentricity)
      eccentricity = distance[u];
  free(distance);
  return eccentricity;
}

static unsigned countSimpleCyclesThroughVertexDfs(const Graph *g, unsigned u, unsigned v, bool visited[g->size], unsigned length) {
  if (v >= g->size || visited[v]) return 0;
  if (u == v && length >= 3) return 1;
  visited[v] = true;
  unsigned count = 0;
  for (Edge *e = g->edges[v]; e; e = e->next)
    count += countSimpleCyclesThroughVertexDfs(g, u, e->destination, visited, length + 1);
  visited[v] = false;
  return count;
}

unsigned countSimpleCyclesThroughVertex(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return 0;
  bool visited[g->size] = {};
  unsigned count = 0;
  for (Edge *e = g->edges[v]; e; e = e->next)
    count += countSimpleCyclesThroughVertexDfs(g, v, e->destination, visited, 1);
  return count;
}

unsigned count_in_neighbors(const Graph *g, unsigned u) {
  if (!g || !g->edges) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (u != v && has_directed_edge(g, v, u))
      n++;
  return n;
}

unsigned count_out_neighbors(const Graph *g, unsigned u) {
  if (!g || !g->edges) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (u != v && has_directed_edge(g, u, v))
      n++;
  return n;
}

unsigned count_neighbors(const Graph *g, unsigned u) {
  if (!g || !g->edges) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (u != v && (has_directed_edge(g, u, v) || has_directed_edge(g, v, u)))
      n++;
  return n;
}

unsigned calculate_vertex_h_index(const Graph *g, unsigned u) {
  if (!is_valid(g) || u >= g->size) return 0;

  unsigned count = count_out_neighbors(g, u);
  if (count == 0) return 0;

  unsigned neighbors[count];
  unsigned i = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (u != v && has_directed_edge(g, u, v)) {
      neighbors[i] = count_out_neighbors(g, v);
      if (has_directed_edge(g, v, u)) neighbors[i]--;
      i++;
    }

  sort_unsigned_descending(count, neighbors);

  unsigned h = 0;
  while (h < count && neighbors[h] >= h + 1) h++;
  return h;
}

unsigned get_neighbor(const Graph *g, unsigned v, unsigned i) {
  if (!g || !g->edges || v >= g->size) return UINT_MAX;
  unsigned j = 0;
  for (unsigned u = 0; u < g->size; u++)
    if (has_directed_edge(g, v, u)) {
      if (j == i) return u;
      j++;
    }
  return UINT_MAX;
}

unsigned get_neighborhood_size(const Graph *g, unsigned v, unsigned k) {
  unsigned *distances = calculateUnweightedDistances(g, v);
  if (!distances) return 0;
  unsigned n = 0;
  for (unsigned u = 0; u < g->size; u++)
    if (distances[u] <= k)
      n++;
  free(distances);
  return n;
}

unsigned count_common_neighbors(const Graph *g, unsigned u, unsigned v) {
  if (!is_valid(g) || u >= g->size || v >= g->size) return 0;
  bool u_neighbors[g->size] = {}, v_neighbors[g->size] = {};
  for (Edge *e = g->edges[u]; e; e = e->next) u_neighbors[e->destination] = true;
  for (Edge *e = g->edges[v]; e; e = e->next) v_neighbors[e->destination] = true;
  unsigned count = 0;
  for (unsigned i = 0; i < g->size; i++)
    if (u_neighbors[i] && v_neighbors[i]) count++;
  return count;
}

unsigned count_shortest_paths(const Graph *g, unsigned u, unsigned v) {
  if (!is_valid(g) || u >= g->size || v >= g->size) return 0;
  double distance[g->size];
  unsigned paths[g->size] = {};
  bool visited[g->size] = {};
  for (unsigned x = 0; x < g->size; x++) distance[x] = INFINITY;
  distance[u] = 0;
  paths[u] = 1;
  while (true) {
    unsigned x = UINT_MAX;
    double minimum = INFINITY;
    for (unsigned y = 0; y < g->size; y++)
      if (!visited[y] && distance[y] < minimum) {
        minimum = distance[y];
        x = y;
      }
    if (x == UINT_MAX || x == v) break;
    visited[x] = true;
    for (Edge *e = g->edges[x]; e; e = e->next)
      if (!visited[e->destination]) {
        if (distance[x] + e->weight < distance[e->destination]) {
          distance[e->destination] = distance[x] + e->weight;
          paths[e->destination] = paths[x];
        } else if (distance[x] + e->weight == distance[e->destination]) {
          paths[e->destination] = paths[e->destination] > UINT_MAX - paths[x] ? UINT_MAX : paths[e->destination] + paths[x];
        }
      }
  }
  return paths[v];
}

unsigned calculate_unweighted_distance(const Graph *g, unsigned u, unsigned v) {
  if (!g || v >= g->size) return UINT_MAX;
  unsigned *distances = calculateUnweightedDistances(g, u);
  if (!distances) return UINT_MAX;
  unsigned d = distances[v];
  free(distances);
  return d;
}

unsigned count_matching_edges(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size) return 0;
  unsigned n = 0;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination == v)
      n++;
  return n;
}

unsigned calculate_local_vertex_connectivity(const Graph *g, unsigned u, unsigned v) {
  if (!is_valid(g) || u >= g->size || v >= g->size || u == v) return 0;
  if (has_directed_edge(g, u, v)) return g->size - 1;
  bool *cut = get_local_vertex_cut(g, u, v);
  unsigned connectivity = count_subset_elements(g->size, cut);
  free(cut);
  return connectivity;
}

unsigned calculate_local_edge_connectivity(const Graph *g, unsigned u, unsigned v) {
  Graph *unweighted = createUnweighted(g);
  if (!unweighted) return 0;
  unsigned flow = (unsigned)round(calculate_edmonds_karp_maximum_flow(unweighted, u, v));
  delete_graph(unweighted);
  return flow;
}

static void canReachTargetHelper(const Graph *g, unsigned v, bool *reach) {
  reach[v] = true;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination == v && !reach[u])
        canReachTargetHelper(g, u, reach);
}

static bool hasInfiniteWalkHelper(const Graph *g, unsigned v, const bool *reach, bool *visiting) {
  if (v >= g->size) return false;
  if (visiting[v]) return reach[v];
  visiting[v] = true;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (hasInfiniteWalkHelper(g, e->destination, reach, visiting))
      return true;
  visiting[v] = false;
  return false;
}

static unsigned countAcyclicWalksHelper(const Graph *g, unsigned u, unsigned v, const bool *reach) {
  if (u >= g->size || !reach[u]) return 0;
  if (u == v) return 1;
  unsigned total = 0;
  for (Edge *e = g->edges[u]; e; e = e->next) {
    unsigned result = countAcyclicWalksHelper(g, e->destination, v, reach);
    if (total > UINT_MAX - result)
      return UINT_MAX;
    else
      total += result;
  }
  return total;
}

unsigned countWalks(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return 0;
  bool reach[g->size] = {};
  bool visiting[g->size] = {};
  canReachTargetHelper(g, v, reach);
  if (hasInfiniteWalkHelper(g, u, reach, visiting)) return UINT_MAX;
  return countAcyclicWalksHelper(g, u, v, reach);
}

static unsigned countPathsDfs(const Graph *g, unsigned u, unsigned v, bool visited[g->size]) {
  if (u == v) return 1;
  if (visited[u]) return 0;
  visited[u] = true;
  unsigned count = 0;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination < g->size)
      count += countPathsDfs(g, e->destination, v, visited);
  visited[u] = false;
  return count;
}

unsigned countPaths(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return 0;
  bool visited[g->size] = {};
  return countPathsDfs(g, u, v, visited);
}

static unsigned countDirectedTrailsDfs(const Graph *g, unsigned u, unsigned v, unsigned capacity[g->size][g->size]) {
  unsigned trails = u == v ? 1 : 0;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination < g->size && capacity[u][e->destination] > 0) {
      capacity[u][e->destination]--;
      trails += countDirectedTrailsDfs(g, e->destination, v, capacity);
      capacity[u][e->destination]++;
    }
  return trails;
}

unsigned countDirectedTrails(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return 0;
  unsigned capacity[g->size][g->size] = {};
  for (unsigned w = 0; w < g->size; w++)
    for (Edge *e = g->edges[w]; e; e = e->next)
      if (e->destination < g->size)
        capacity[w][e->destination]++;
  return countDirectedTrailsDfs(g, u, v, capacity);
}

static unsigned countUndirectedTrailsDfs(const Graph *g, unsigned u, unsigned v, unsigned available[g->size][g->size]) {
  unsigned trails = u == v;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination < g->size && available[u][e->destination] > 0 && available[e->destination][u] > 0) {
      available[u][e->destination]--;
      if (u != e->destination) available[e->destination][u]--;
      trails += countUndirectedTrailsDfs(g, e->destination, v, available);
      available[u][e->destination]++;
      if (u != e->destination) available[e->destination][u]++;
    }
  return trails;
}

unsigned countUndirectedTrails(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return 0;
  unsigned available[g->size][g->size] = {};
  for (unsigned w = 0; w < g->size; w++)
    for (Edge *e = g->edges[w]; e; e = e->next)
      if (e->destination < g->size)
        available[w][e->destination]++;
  return countUndirectedTrailsDfs(g, u, v, available);
}

static unsigned countSimpleCyclesThroughEdgeDfs(const Graph *g, unsigned u, unsigned v, bool visited[g->size]) {
  if (v >= g->size || visited[v]) return 0;
  if (u == v) return 1;
  visited[v] = true;
  unsigned count = 0;
  for (Edge *e = g->edges[v]; e; e = e->next)
    count += countSimpleCyclesThroughEdgeDfs(g, u, e->destination, visited);
  visited[v] = false;
  return count;
}

unsigned countSimpleCyclesThroughEdge(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size || !has_directed_edge(g, u, v)) return 0;
  bool visited[g->size] = {};
  visited[v] = true;
  unsigned count = 0;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination != u)
      count += countSimpleCyclesThroughEdgeDfs(g, u, e->destination, visited);
  return count;
}

unsigned count_matching_weighted_edges(const Graph *g, unsigned u, unsigned v, double weight) {
  if (!g || !g->edges || u >= g->size) return 0;
  unsigned n = 0;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination == v && e->weight == weight)
      n++;
  return n;
}

unsigned get_unweighted_edge_occurrence(const Graph *g, unsigned v, const Edge *e) {
  if (!g || !g->edges || v >= g->size) return 0;
  unsigned occurrence = 0;
  for (Edge *e2 = g->edges[v]; e2 != e; e2 = e2->next)
    if (e2->destination == e->destination)
      occurrence++;
  return occurrence;
}

unsigned get_weighted_edge_occurrence(const Graph *g, unsigned v, const Edge *e) {
  if (!g || !g->edges || v >= g->size) return 0;
  unsigned occurrence = 0;
  for (Edge *e2 = g->edges[v]; e2 != e; e2 = e2->next)
    if (e2->destination == e->destination && e2->weight == e->weight)
      occurrence++;
  return occurrence;
}

unsigned calculate_cut_size(const Graph *g, const bool *set) {
  if (!g || !g->edges || !set) return 0;
  unsigned n = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size && set[v] && !set[e->destination])
        n++;
  return n;
}

unsigned calculate_bandwidth(const Graph *g, const unsigned *ordering) {
  if (!is_valid(g) || g->size == 0 || !ordering) return 0;
  unsigned position[g->size];
  for (unsigned i = 0; i < g->size; i++) {
    if (ordering[i] >= g->size) return 0;
    position[ordering[i]] = i;
  }
  unsigned bandwidth = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next) {
      unsigned i = position[v], j = position[e->destination];
      bandwidth = unsignedMaximum(bandwidth, i >= j ? i - j : j - i);
    }
  return bandwidth;
}

unsigned calculate_layout_pathwidth(const Graph *g, const unsigned *ordering) {
  unsigned maximum = 0;
  for (unsigned i = 0; i < g->size; i++) {
    unsigned separation = 0;
    for (unsigned j = 0; j <= i; j++)
      for (Edge *e = g->edges[ordering[j]]; e; e = e->next) {
        bool external = true;
        for (unsigned k = 0; k <= i; k++)
          if (ordering[k] == e->destination)
            external = false;
        if (external) {
          separation++;
          break;
        }
      }
    if (separation > maximum) maximum = separation;
  }
  return maximum;
}

static unsigned count_subgraph_iso_rec(const Graph *g1, const Graph *g2, unsigned v1, unsigned map[g1->size], bool used[g2->size]) {
  if (v1 == g1->size) {
    for (unsigned u = 0; u < g1->size; u++)
      for (unsigned v = 0; v < g1->size; v++)
        if (count_matching_edges(g1, u, v) > count_matching_edges(g2, map[u], map[v]))
          return 0;
    return 1;
  }
  unsigned total = 0;
  for (unsigned v2 = 0; v2 < g2->size; v2++)
    if (!used[v2]) {
      used[v2] = true;
      map[v1] = v2;
      total += count_subgraph_iso_rec(g1, g2, v1 + 1, map, used);
      used[v2] = false;
    }
  return total;
}

unsigned count_subgraph_isomorphisms(const Graph *subgraph, const Graph *g) {
  if (!is_valid(subgraph) || !is_valid(g) || subgraph->size > g->size) return 0;
  if (subgraph->size == 0) return 1;
  unsigned map[subgraph->size] = {};
  bool used[g->size] = {};
  return count_subgraph_iso_rec(subgraph, g, 0, map, used);
}

static unsigned count_induced_subgraph_iso_rec(const Graph *g1, const Graph *g2, unsigned v1, unsigned map[g1->size], bool used[g2->size]) {
  if (v1 == g1->size) {
    for (unsigned u = 0; u < g1->size; u++)
      for (unsigned v = 0; v < g1->size; v++)
        if (count_matching_edges(g1, u, v) != count_matching_edges(g2, map[u], map[v]))
          return 0;
    return 1;
  }
  unsigned total = 0;
  for (unsigned v2 = 0; v2 < g2->size; v2++)
    if (!used[v2]) {
      used[v2] = true;
      map[v1] = v2;
      total += count_induced_subgraph_iso_rec(g1, g2, v1 + 1, map, used);
      used[v2] = false;
    }
  return total;
}

unsigned count_induced_subgraph_isomorphisms(const Graph *subgraph, const Graph *g) {
  if (!is_valid(subgraph) || !is_valid(g) || subgraph->size > g->size) return 0;
  if (subgraph->size == 0) return 1;
  unsigned map[subgraph->size] = {};
  bool used[g->size] = {};
  return count_induced_subgraph_iso_rec(subgraph, g, 0, map, used);
}



[[nodiscard]] unsigned *get_in_degrees(const Graph *g) {
  if (!g) return nullptr;
  unsigned *degrees = malloc(g->size * sizeof(unsigned));
  if (!degrees) return nullptr;
  for (unsigned v = 0; v < g->size; v++) degrees[v] = getInDegree(g, v);
  return degrees;
}

[[nodiscard]] unsigned *get_out_degrees(const Graph *g) {
  if (!g) return nullptr;
  unsigned *degrees = calloc(g->size, sizeof(unsigned));
  if (!degrees) return nullptr;
  for (unsigned v = 0; v < g->size; v++) degrees[v] = get_out_degree(g, v);
  return degrees;
}

[[nodiscard]] unsigned *get_degrees(const Graph *g) {
  if (!g) return nullptr;
  unsigned *degrees = malloc(g->size * sizeof(unsigned));
  if (!degrees) return nullptr;
  for (unsigned v = 0; v < g->size; v++) degrees[v] = getDegree(g, v);
  return degrees;
}

[[nodiscard]] unsigned *get_in_degree_distribution(const Graph *g) {
  if (!g) return nullptr;
  unsigned *distribution = calloc(g->size, sizeof(unsigned));
  if (g->size == 0 || !distribution) return distribution;
  for (unsigned v = 0; v < g->size; v++) {
    unsigned degree = getInDegree(g, v);
    if (degree < g->size) distribution[degree]++;
  }
  return distribution;
}

[[nodiscard]] unsigned *get_out_degree_distribution(const Graph *g) {
  if (!g) return nullptr;
  unsigned *distribution = calloc(g->size, sizeof(unsigned));
  if (g->size == 0 || !distribution) return distribution;
  for (unsigned v = 0; v < g->size; v++) {
    unsigned degree = get_out_degree(g, v);
    if (degree < g->size) distribution[degree]++;
  }
  return distribution;
}

[[nodiscard]] unsigned *findGreedyVertexColoring(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  unsigned *colors = malloc(g->size * sizeof(unsigned));
  if (!colors) return nullptr;
  for (unsigned v = 0; v < g->size; v++) colors[v] = UINT_MAX;
  bool available[g->size];
  for (unsigned u = 0; u < g->size; u++) {
    for (unsigned c = 0; c < g->size; c++) available[c] = true;
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && colors[e->destination] != UINT_MAX)
        available[colors[e->destination]] = false;
    for (unsigned v = 0; v < g->size; v++)
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination == u && colors[v] != UINT_MAX)
          available[colors[v]] = false;
    unsigned c = 0;
    while (!available[c]) c++;
    colors[u] = c;
  }
  return colors;
}

[[nodiscard]] unsigned *find_optimal_vertex_coloring(const Graph *g) {
  return find_minimum_vertex_coloring(g, is_proper_coloring);
}

[[nodiscard]] unsigned *find_welch_powell_graph_coloring(const Graph *g) {
  if (!is_valid(g) || g->size == 0 || has_self_loops(g)) return nullptr;
  unsigned n = g->size;
  unsigned *colors = malloc(n * sizeof(unsigned));
  if (!colors) return nullptr;

  unsigned order[n], deg[n];
  for (unsigned v = 0; v < n; v++) {
    order[v] = v;
    deg[v] = count_neighbors(g, v);
    colors[v] = UINT_MAX;
  }

  for (unsigned i = 0; i < n; i++) {
    unsigned max_idx = i;
    for (unsigned j = i + 1; j < n; j++)
      if (deg[order[j]] > deg[order[max_idx]])
        max_idx = j;
    swap_unsigned(&order[i], &order[max_idx]);
  }

  for (unsigned color = 0, colored = 0; colored < n; color++)
    for (unsigned i = 0; i < n; i++) {
      unsigned u = order[i];
      if (colors[u] != UINT_MAX) continue;
      bool conflict = false;
      for (unsigned v = 0; v < n; v++)
        if (colors[v] == color && (has_directed_edge(g, u, v) || has_directed_edge(g, v, u)))
          conflict = true;
      if (!conflict) {
        colors[u] = color;
        colored++;
      }
    }

  return colors;
}

[[nodiscard]] unsigned *find_greedy_edge_coloring(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  unsigned edge_count = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < u)
        edge_count++;
  if (edge_count == 0) return nullptr;
  unsigned *colors = malloc(edge_count * sizeof(unsigned));
  for (unsigned u = 0; u < edge_count; u++) colors[u] = edge_count;
  unsigned i = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e1 = g->edges[u]; e1; e1 = e1->next) {
      if (e1->destination >= u) continue;
      bool used_colors[edge_count] = {};
      unsigned j = 0;
      for (unsigned v = 0; v < g->size; v++)
        for (Edge *e2 = g->edges[v]; e2; e2 = e2->next) {
          if (e2->destination >= v) continue;
          if (i != j && colors[j] != edge_count)
            if (u == v || u == e2->destination || e1->destination == v || e1->destination == e2->destination)
              used_colors[colors[j]] = true;
          j++;
        }
      unsigned color = 0;
      while (used_colors[color]) color++;
      colors[i] = color;
      i++;
    }
  return colors;
}

static bool find_optimal_edge_coloring_recursive(const Graph *g, unsigned *coloring, unsigned num_edges, unsigned i, unsigned max_colors) {
  if (i >= num_edges) return is_proper_edge_coloring(g, coloring);
  for (unsigned color = 0; color < max_colors; color++) {
    coloring[i] = color;
    if (find_optimal_edge_coloring_recursive(g, coloring, num_edges, i + 1, max_colors)) return true;
  }
  return false;
}

[[nodiscard]] unsigned *find_optimal_edge_coloring(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  unsigned total_edges = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (v < e->destination)
        total_edges++;
  if (total_edges == 0) return nullptr;
  unsigned *coloring = malloc(total_edges * sizeof(unsigned));
  if (!coloring) return nullptr;
  for (unsigned max_colors = 1; max_colors <= total_edges; max_colors++)
    if (find_optimal_edge_coloring_recursive(g, coloring, total_edges, 0, max_colors))
      return coloring;
  free(coloring);
  return nullptr;
}

[[nodiscard]] unsigned *get_weakly_connected_components(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  unsigned *components = malloc(g->size * sizeof(unsigned));
  if (g->size == 0 || !components) return components;

  Graph *underlying = createUnderlying(g);
  if (!underlying) {
    free(components);
    return nullptr;
  }

  bool visited[g->size] = {};
  for (unsigned v = 0; v < g->size; v++) {
    if (visited[v]) continue;
    bool *reachable = getVerticesReachableFrom(underlying, v);
    if (!reachable) {
      delete_graph(underlying);
      free(components);
      return nullptr;
    }
    for (unsigned u = 0; u < g->size; u++)
      if (reachable[u]) {
        visited[u] = true;
        components[u] = v;
      }
    free(reachable);
  }

  delete_graph(underlying);
  return components;
}

[[nodiscard]] unsigned *get_strongly_connected_components(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  unsigned *components = malloc(g->size * sizeof(unsigned));
  if (g->size == 0 || !components) return components;
  for (unsigned v = 0; v < g->size; v++) {
    components[v] = v;
    for (unsigned u = 0; u < v; u++)
      if (has_path(g, u, v) && has_path(g, v, u)) {
        components[v] = u;
        break;
      }
  }
  return components;
}

static void tarjan_dfs(
  const Graph *g, unsigned u, unsigned *timer, unsigned index[], unsigned lowlink[],
  bool on_stack[], unsigned stack[], unsigned *stack_top, unsigned comp[], unsigned *comp_count)
{
  index[u] = lowlink[u] = (*timer)++;
  stack[(*stack_top)++] = u;
  on_stack[u] = true;

  for (Edge *e = g->edges[u]; e; e = e->next) {
    unsigned v = e->destination;
    if (v >= g->size) continue;
    if (index[v] == UINT_MAX) {
      tarjan_dfs(g, v, timer, index, lowlink, on_stack, stack, stack_top, comp, comp_count);
      lowlink[u] = unsignedMinimum(lowlink[u], lowlink[v]);
    } else if (on_stack[v]) {
      lowlink[u] = unsignedMinimum(lowlink[u], index[v]);
    }
  }

  if (lowlink[u] == index[u]) {
    unsigned cid = (*comp_count)++;
    while (true) {
      unsigned w = stack[--(*stack_top)];
      on_stack[w] = false;
      comp[w] = cid;
      if (w == u) break;
    }
  }
}

[[nodiscard]] unsigned *get_strongly_connected_components_by_tarjan(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  unsigned n = g->size;
  unsigned *comp = malloc(n * sizeof(unsigned));
  if (n == 0 || !comp) return comp;

  unsigned index[n], lowlink[n], stack[n];
  bool on_stack[n] = {};
  for (unsigned v = 0; v < n; v++) index[v] = UINT_MAX;

  unsigned timer = 0, stack_top = 0, comp_count = 0;
  for (unsigned v = 0; v < n; v++)
    if (index[v] == UINT_MAX)
      tarjan_dfs(g, v, &timer, index, lowlink, on_stack, stack, &stack_top, comp, &comp_count);

  return comp;
}

[[nodiscard]] unsigned *get_topological_sort(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  unsigned *order = malloc(g->size * sizeof(unsigned));
  if (g->size == 0 || !order) return order;
  for (unsigned v = 0; v < g->size; v++) order[v] = v;
  do {
    if (is_topological_sort(g, order)) return order;
  } while (next_permutation(g->size, order));
  free(order);
  return nullptr;
}

[[nodiscard]] unsigned *find_maximum_unweighted_matching(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  unsigned *match = malloc(g->size * sizeof(unsigned));
  if (!match) return nullptr;
  for (unsigned i = 0; i < g->size; i++) match[i] = UINT_MAX;
  unsigned m = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u < e->destination && e->destination < g->size) m++;
  if (m == 0) return match;
  unsigned eu[m], ev[m], idx = 0, best_size = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u < e->destination && e->destination < g->size) {
        eu[idx] = u;
        ev[idx++] = e->destination;
      }
  bool set[m] = {};
  while (next_subset(m, set)) {
    bool used[g->size] = {}, valid = true;
    unsigned count = 0;
    for (unsigned i = 0; i < m && valid; i++)
      if (set[i]) {
        if (used[eu[i]] || used[ev[i]]) valid = false;
        else { used[eu[i]] = used[ev[i]] = true; count++; }
      }
    if (valid && count > best_size) {
      for (unsigned i = 0; i < g->size; i++) match[i] = UINT_MAX;
      for (unsigned i = 0; i < m; i++)
        if (set[i]) { match[eu[i]] = ev[i]; match[ev[i]] = eu[i]; }
      best_size = count;
    }
  }
  return match;
}

[[nodiscard]] unsigned *find_maximum_weighted_matching(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  unsigned *match = malloc(g->size * sizeof(unsigned));
  if (!match) return nullptr;
  for (unsigned i = 0; i < g->size; i++) match[i] = UINT_MAX;
  unsigned m = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u < e->destination && e->destination < g->size) m++;
  if (m == 0) return match;
  unsigned eu[m], ev[m], idx = 0;
  double ew[m], best_weight = 0.0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u < e->destination && e->destination < g->size) {
        eu[idx] = u;
        ev[idx] = e->destination;
        ew[idx++] = e->weight;
      }
  bool set[m] = {};
  while (next_subset(m, set)) {
    bool used[g->size] = {}, valid = true;
    double weight = 0.0;
    for (unsigned i = 0; i < m && valid; i++)
      if (set[i]) {
        if (used[eu[i]] || used[ev[i]]) valid = false;
        else { used[eu[i]] = used[ev[i]] = true; weight += ew[i]; }
      }
    if (valid && weight > best_weight) {
      for (unsigned i = 0; i < g->size; i++) match[i] = UINT_MAX;
      for (unsigned i = 0; i < m; i++)
        if (set[i]) { match[eu[i]] = ev[i]; match[ev[i]] = eu[i]; }
      best_weight = weight;
    }
  }
  return match;
}

[[nodiscard]] unsigned *find_maximum_bipartite_matching(const Graph *g) {
  if (!is_bipartite(g)) return nullptr;
  return find_maximum_unweighted_matching(g);
}

[[nodiscard]] unsigned *find_minimum_edge_cover(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  if (g->size == 0) return malloc(sizeof(unsigned));
  unsigned m = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u <= e->destination && e->destination < g->size) m++;
  if (m == 0) return nullptr;
  unsigned eu[m], ev[m], idx = 0, best_size = UINT_MAX;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u <= e->destination && e->destination < g->size) {
        eu[idx] = u;
        ev[idx++] = e->destination;
      }
  bool set[m] = {}, best_set[m] = {};
  while (next_subset(m, set)) {
    bool covered[g->size] = {};
    unsigned count = 0, cov_count = 0;
    for (unsigned i = 0; i < m; i++)
      if (set[i]) {
        count++;
        if (!covered[eu[i]]) { covered[eu[i]] = true; cov_count++; }
        if (!covered[ev[i]]) { covered[ev[i]] = true; cov_count++; }
      }
    if (cov_count == g->size && count < best_size) {
      best_size = count;
      for (unsigned i = 0; i < m; i++) best_set[i] = set[i];
    }
  }
  if (best_size == UINT_MAX) return nullptr;
  unsigned *cover = malloc(g->size * sizeof(unsigned));
  if (!cover) return nullptr;
  for (unsigned i = 0; i < g->size; i++) cover[i] = UINT_MAX;
  for (unsigned i = 0; i < m; i++)
    if (best_set[i]) {
      if (cover[eu[i]] == UINT_MAX) cover[eu[i]] = ev[i];
      if (cover[ev[i]] == UINT_MAX) cover[ev[i]] = eu[i];
    }
  return cover;
}

[[nodiscard]] unsigned *findApproximatedMinimumEdgeCover(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  unsigned *cover = malloc(g->size * sizeof(unsigned));
  if (!cover) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    cover[v] = UINT_MAX;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (cover[v] == UINT_MAX && e->destination < g->size && cover[e->destination] == UINT_MAX && v != e->destination) {
        cover[v] = e->destination;
        cover[e->destination] = v;
      }
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (cover[v] == UINT_MAX || (e->destination < g->size && cover[e->destination] == UINT_MAX)) {
        cover[v] = e->destination;
        cover[e->destination] = v;
      }
  return cover;
}

[[nodiscard]] unsigned *calculate_core_decomposition(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  unsigned *core = malloc(g->size * sizeof(unsigned));
  if (g->size == 0 || !core) return core;
  unsigned degree[g->size] = {};
  bool removed[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    degree[v] = get_out_degree(g, v);
  unsigned currentCore = 0;
  for (unsigned step = 0; step < g->size; step++) {
    unsigned minV = UINT_MAX;
    for (unsigned v = 0; v < g->size; v++)
      if (!removed[v] && (minV == UINT_MAX || degree[v] < degree[minV]))
        minV = v;
    if (degree[minV] > currentCore) currentCore = degree[minV];
    core[minV] = currentCore;
    removed[minV] = true;
    for (Edge *e = g->edges[minV]; e; e = e->next)
      if (e->destination < g->size && !removed[e->destination] && degree[e->destination] > 0)
        degree[e->destination]--;
  }
  return core;
}

[[nodiscard]] unsigned *findCommunities(const Graph *g) {
  if (!g || g->size == 0) return nullptr;
  unsigned *partition = malloc(g->size * sizeof(unsigned));
  if (!partition) return nullptr;
  for (unsigned v = 0; v < g->size; v++) partition[v] = v;
  double current_modularity = calculate_modularity(g, partition);
  bool active = true;
  while (active) {
    active = false;
    for (unsigned u = 0; u < g->size; u++) {
      unsigned original_community = partition[u];
      unsigned best_community = original_community;
      double maximum_modularity = current_modularity;
      for (Edge *e = g->edges[u]; e; e = e->next) {
        if (e->destination >= g->size || partition[e->destination] == best_community) continue;
        partition[u] = partition[e->destination];
        double next_modularity = calculate_modularity(g, partition);
        if (next_modularity > maximum_modularity) {
          maximum_modularity = next_modularity;
          best_community = partition[u];
        }
      }
      partition[u] = best_community;
      if (best_community != original_community) {
        current_modularity = maximum_modularity;
        active = true;
      }
    }
  }
  return partition;
}

[[nodiscard]] unsigned *findKTrusses(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  unsigned *truss = calloc(g->size, sizeof(unsigned));
  if (!truss) return nullptr;
  bool adjacent[g->size][g->size] = {};
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u != e->destination && e->destination < g->size) {
        adjacent[u][e->destination] = true;
        adjacent[e->destination][u] = true;
      }
  for (unsigned k = 2; k <= g->size; k++) {
    bool changed = true;
    while (changed) {
      changed = false;
      for (unsigned u = 0; u < g->size; u++)
        for (unsigned v = 0; v < g->size; v++)
          if (adjacent[u][v]) {
            unsigned triangles = 0;
            for (unsigned w = 0; w < g->size; w++)
              if (adjacent[u][w] && adjacent[v][w])
                triangles++;
            if (triangles < k - 2) {
              adjacent[u][v] = false;
              adjacent[v][u] = false;
              changed = true;
            }
          }
    }
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        if (adjacent[u][v])
          truss[u] = k;
  }
  return truss;
}

[[nodiscard]] unsigned *find_degeneracy_ordering(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  unsigned *order = malloc(g->size * sizeof(unsigned));
  if (g->size == 0 || !order) return order;
  bool removed[g->size] = {};
  for (unsigned step = 0; step < g->size; step++) {
    unsigned minV = UINT_MAX;
    unsigned minDegree = UINT_MAX;
    for (unsigned v = 0; v < g->size; v++) {
      if (removed[v]) continue;
      unsigned degree = 0;
      for (unsigned u = 0; u < g->size; u++)
        if (u != v && !removed[u] && has_directed_edge(g, v, u))
          degree++;
      if (degree < minDegree) {
        minDegree = degree;
        minV = v;
      }
    }
    order[step] = minV;
    removed[minV] = true;
  }
  return order;
}

static void find_max_clique(
  const Graph *g, bool remaining[], bool current[], bool best[], unsigned *best_size, unsigned v, unsigned current_size)
{
  if (v >= g->size) {
    if (current_size > *best_size) {
      *best_size = current_size;
      for (unsigned v = 0; v < g->size; v++) best[v] = current[v];
    }
    return;
  }
  find_max_clique(g, remaining, current, best, best_size, v + 1, current_size);
  if (remaining[v] && is_clique_extension(g, current, v)) {
    current[v] = true;
    find_max_clique(g, remaining, current, best, best_size, v + 1, current_size + 1);
    current[v] = false;
  }
}

[[nodiscard]] unsigned *calculate_clique_peeling(const Graph *g) {
  if (!g || g->size == 0) return nullptr;
  unsigned *result = malloc(g->size * sizeof(unsigned));
  if (!result) return nullptr;
  bool remaining[g->size];
  bool current[g->size] = {};
  bool best[g->size] = {};
  for (unsigned v = 0; v < g->size; v++) remaining[v] = true;
  unsigned peeled_count = 0;
  unsigned clique_index = 0;
  while (peeled_count < g->size) {
    unsigned best_size = 0;
    for (unsigned v = 0; v < g->size; v++) best[v] = false;
    find_max_clique(g, remaining, current, best, &best_size, 0, 0);
    for (unsigned v = 0; v < g->size; v++)
      if (best[v]) {
        result[v] = clique_index;
        remaining[v] = false;
        peeled_count++;
      }
    clique_index++;
  }
  return result;
}

[[nodiscard]] unsigned *calculate_unweighted_eccentricity_distribution(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  unsigned **distance = calculate_all_pairs_unweighted_distances(g);
  if (!distance) return nullptr;
  unsigned *distribution = calloc(g->size + 1, sizeof(unsigned));
  if (distribution)
    for (unsigned u = 0; u < g->size; u++) {
      unsigned eccentricity = 0;
      for (unsigned v = 0; v < g->size; v++)
        eccentricity = unsignedMaximum(eccentricity, unsignedMinimum(distance[u][v], g->size));
      distribution[eccentricity]++;
    }
  for (unsigned u = 0; u < g->size; u++) free(distance[u]);
  free(distance);
  return distribution;
}

[[nodiscard]] unsigned *find_k_cores_distribution(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  if (g->size == 0) return calloc(1, sizeof(unsigned));
  unsigned n = g->size;
  unsigned *dist = calloc(n, sizeof(unsigned));
  if (!dist) return nullptr;
  for (unsigned k = 0; k < n; k++) {
    bool active[n];
    for (unsigned u = 0; u < n; u++) active[u] = true;
    unsigned deg[n] = {};
    for (unsigned u = 0; u < n; u++)
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination != u)
          deg[u]++;
    bool changed = true;
    while (changed) {
      changed = false;
      for (unsigned u = 0; u < n; u++)
        if (active[u] && deg[u] < k) {
          active[u] = false;
          changed = true;
          for (Edge *e = g->edges[u]; e; e = e->next)
            if (e->destination < n && active[e->destination] && deg[e->destination] > 0)
              deg[e->destination]--;
        }
    }
    unsigned count = 0;
    for (unsigned u = 0; u < n; u++)
      if (active[u])
        count++;
    dist[k] = count;
    if (count == 0) break;
  }
  return dist;
}

[[nodiscard]] unsigned *find_tsp_tour(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return nullptr;
  unsigned n = g->size;
  unsigned *best = malloc((n + 1) * sizeof(unsigned));
  if (!best) return nullptr;
  if (n == 1) {
    if (!has_directed_edge(g, 0, 0)) {
      free(best);
      return nullptr;
    }
    best[0] = best[1] = 0;
    return best;
  }
  unsigned p[n];
  for (unsigned v = 0; v < n; v++) p[v] = v;
  double min_weight = INFINITY;
  do {
    bool valid = true;
    double weight = 0;
    for (unsigned i = 0; i < n && valid; i++) {
      unsigned u = p[i], v = p[(i + 1) % n];
      if (!has_directed_edge(g, u, v)) {
        valid = false;
      } else {
        double edge_min = INFINITY;
        for (Edge *e = g->edges[u]; e; e = e->next)
          if (e->destination == v && e->weight < edge_min)
            edge_min = e->weight;
        weight += edge_min;
      }
    }
    if (valid && weight < min_weight) {
      min_weight = weight;
      for (unsigned i = 0; i < n; i++) best[i] = p[i];
      best[n] = p[0];
    }
  } while (next_permutation(n - 1, p + 1));
  if (min_weight == INFINITY) {
    free(best);
    return nullptr;
  }
  return best;
}

[[nodiscard]] unsigned *get_condensation_dag_ordering(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  Graph *condensation = create_strongly_connected_components_quotient(g);
  if (!condensation) return nullptr;
  unsigned *ordering = get_topological_sort(condensation);
  delete_graph(condensation);
  return ordering;
}

static bool can_partition_vertices_rec(
  const Graph *g, unsigned *coloring, unsigned v, unsigned k, bool (*predicate)(const Graph *, const unsigned *))
{
  if (v >= g->size) return predicate(g, coloring);
  for (unsigned c = 0; c < k; c++) {
    coloring[v] = c;
    if (can_partition_vertices_rec(g, coloring, v + 1, k, predicate)) return true;
  }
  return false;
}

[[nodiscard]] unsigned *find_minimum_vertex_coloring(const Graph *g, bool (*predicate)(const Graph *, const unsigned *)) {
  if (!is_valid(g) || !predicate) return nullptr;
  unsigned *coloring = malloc(g->size * sizeof(unsigned));
  if (!coloring) return nullptr;
  for (unsigned k = 0; k <= g->size; k++)
    if (can_partition_vertices_rec(g, coloring, 0, k, predicate))
      return coloring;
  free(coloring);
  return nullptr;
}

[[nodiscard]] unsigned *calculateUnweightedDistances(const Graph *g, unsigned v) {
  if (!is_valid(g) || v >= g->size) return nullptr;
  unsigned *distances = malloc(g->size * sizeof(unsigned));
  unsigned *queue = malloc(g->size * sizeof(unsigned));
  if (!distances || !queue) {
    free(distances);
    free(queue);
    return nullptr;
  }
  for (unsigned u = 0; u < g->size; u++) distances[u] = UINT_MAX;
  distances[v] = 0;
  unsigned head = 0, tail = 0;
  queue[tail++] = v;
  while (head < tail) {
    unsigned u = queue[head++];
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (distances[e->destination] == UINT_MAX) {
        distances[e->destination] = distances[u] + 1;
        queue[tail++] = e->destination;
      }
  }
  free(queue);
  return distances;
}

[[nodiscard]] unsigned *get_pre_order_sort(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return nullptr;
  unsigned *order = calloc(g->size, sizeof(unsigned));
  if (!order) return nullptr;
  bool visited[g->size] = {};
  unsigned stack[g->size * g->size + 1], top = 0, idx = 0;
  stack[top++] = v;
  while (top > 0) {
    unsigned cur = stack[--top];
    if (visited[cur]) continue;
    visited[cur] = true;
    order[idx++] = cur;
    unsigned start = top;
    for (Edge *e = g->edges[cur]; e; e = e->next)
      if (e->destination < g->size && !visited[e->destination])
        stack[top++] = e->destination;
    for (unsigned l = start, r = top - 1; top > start && l < r; l++, r--) {
      unsigned tmp = stack[l];
      stack[l] = stack[r];
      stack[r] = tmp;
    }
  }
  return order;
}

[[nodiscard]] unsigned *get_post_order_sort(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return nullptr;
  unsigned *order = calloc(g->size, sizeof(unsigned));
  if (!order) return nullptr;
  bool visited[g->size] = {}, done[g->size] = {};
  unsigned stack[g->size * g->size + g->size + 1], top = 0, idx = 0;
  stack[top++] = v;
  while (top > 0) {
    unsigned cur = stack[--top];
    if (visited[cur]) {
      if (!done[cur]) { done[cur] = true; order[idx++] = cur; }
      continue;
    }
    visited[cur] = true;
    stack[top++] = cur;
    unsigned start = top;
    for (Edge *e = g->edges[cur]; e; e = e->next)
      if (e->destination < g->size && !visited[e->destination])
        stack[top++] = e->destination;
    for (unsigned l = start, r = top - 1; top > start && l < r; l++, r--) {
      unsigned tmp = stack[l];
      stack[l] = stack[r];
      stack[r] = tmp;
    }
  }
  return order;
}

[[nodiscard]] unsigned *get_breadth_first_sort(const Graph *g, unsigned v) {
  if (!is_valid(g) || v >= g->size) return nullptr;
  unsigned *result = malloc(g->size * sizeof(unsigned));
  if (!result) return nullptr;
  bool visited[g->size] = {};
  unsigned head = 0, tail = 0;
  for (unsigned u = 0; u < g->size; u++) {
    unsigned start = u == 0 ? v : u <= v ? u - 1 : u;
    if (visited[start]) continue;
    visited[start] = true;
    result[tail++] = start;
    while (head < tail)
      for (Edge *e = g->edges[result[head++]]; e; e = e->next)
        if (!visited[e->destination]) {
          visited[e->destination] = true;
          result[tail++] = e->destination;
        }
  }
  return result;
}

[[nodiscard]] unsigned *calculate_graphlet_degree_vector(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return nullptr;
  unsigned *gdv = calloc(15, sizeof(unsigned));
  if (!gdv) return nullptr;
  unsigned n = g->size;
  for (unsigned a = 0; a < n; a++) {
    if (a == v) continue;
    bool va = has_undirected_edge(g, v, a);
    if (va) gdv[0]++;
    for (unsigned b = a + 1; b < n; b++) {
      if (b == v) continue;
      bool vb = has_undirected_edge(g, v, b), ab = has_undirected_edge(g, a, b);
      if (va && vb && ab) gdv[2]++;
      else if (va && vb) gdv[1]++;
      else if ((va || vb) && ab) gdv[1]++;
      for (unsigned c = b + 1; c < n; c++) {
        if (c == v) continue;
        bool vc = has_undirected_edge(g, v, c), ac = has_undirected_edge(g, a, c), bc = has_undirected_edge(g, b, c);
        unsigned dv = va + vb + vc, da = va + ab + ac, db = vb + ab + bc, dc = vc + ac + bc;
        unsigned m = (dv + da + db + dc) / 2;
        if (m == 6) gdv[14]++;
        else if (m == 5) gdv[dv == 3 ? 13 : 12]++;
        else if (m == 4 && dv == 2 && da == 2 && db == 2 && dc == 2) gdv[8]++;
        else if (m == 4 && (dv == 3 || da == 3 || db == 3 || dc == 3))
          gdv[dv == 3 ? 11 : dv == 1 ? 9 : 10]++;
        else if (m == 3 && (dv == 3 || da == 3 || db == 3 || dc == 3))
          gdv[dv == 3 ? 7 : 6]++;
        else if (m == 3 && dv <= 2 && da <= 2 && db <= 2 && dc <= 2)
          gdv[dv == 2 ? 5 : 4]++;
      }
    }
  }
  return gdv;
}

[[nodiscard]] unsigned *findChinesePostmanTour(const Graph *g, unsigned *length) {
  if (!length) return nullptr;
  *length = 0;
  if (!g || g->size == 0 || !g->edges) return nullptr;

  double distance[g->size][g->size];
  unsigned next_node[g->size][g->size];
  unsigned adjacent[g->size][g->size] = {};
  unsigned degree[g->size] = {};
  unsigned odds[g->size] = {};

  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++) {
      distance[u][v] = u == v ? 0 : INFINITY;
      next_node[u][v] = v;
    }

  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        adjacent[v][e->destination]++;
        degree[v]++;
        if (e->weight < distance[v][e->destination]) distance[v][e->destination] = e->weight;
      }

  for (unsigned w = 0; w < g->size; w++)
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = 0; v < g->size; v++)
        if (distance[u][w] + distance[w][v] < distance[u][v]) {
          distance[u][v] = distance[u][w] + distance[w][v];
          next_node[u][v] = next_node[u][w];
        }

  unsigned odd_count = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (degree[v] % 2 != 0)
      odds[odd_count++] = v;

  bool paired[odd_count] = {};
  for (unsigned i = 0; i < odd_count; i++) {
    if (paired[i]) continue;
    unsigned best_j = UINT_MAX;
    double min_distance = INFINITY;

    for (unsigned j = i + 1; j < odd_count; j++)
      if (!paired[j] && distance[odds[i]][odds[j]] < min_distance) {
        min_distance = distance[odds[i]][odds[j]];
        best_j = j;
      }

    if (best_j != UINT_MAX) {
      paired[i] = paired[best_j] = true;
      unsigned current = odds[i], target = odds[best_j];
      while (current != target) {
        unsigned next = next_node[current][target];
        adjacent[current][next]++;
        adjacent[next][current]++;
        current = next;
      }
    }
  }

  unsigned max_edges = g->size * g->size * 2;
  unsigned current_path[max_edges];

  unsigned *tour = malloc(max_edges * sizeof(unsigned));
  if (!tour) return nullptr;

  unsigned path_top = 0, tour_top = 0;
  current_path[path_top++] = 0;

  while (path_top > 0) {
    unsigned u = current_path[path_top - 1];
    unsigned has_neighbor = 0;

    for (unsigned v = 0; v < g->size; v++)
      if (adjacent[u][v] > 0) {
        adjacent[u][v]--;
        adjacent[v][u]--;
        current_path[path_top++] = v;
        has_neighbor = 1;
        break;
      }

    if (!has_neighbor) tour[tour_top++] = current_path[--path_top];
  }

  *length = tour_top;
  return tour;
}

[[nodiscard]] unsigned *find_eulerian_path_or_circuit(const Graph *g, unsigned *length) {
  if (!length) return nullptr;
  *length = 0;
  unsigned m = count_directed_edges(g);
  if (!is_valid(g) || m == 0) return nullptr;

  unsigned start = getFirstActiveVertex(g), pos = 0, neg = 0;
  for (unsigned v = 0; v < g->size; v++) {
    int diff = (int)get_out_degree(g, v) - (int)getInDegree(g, v);
    if (diff > 1 || diff < -1) return nullptr;
    if (diff == 1) { start = v; pos++; }
    else if (diff == -1) neg++;
  }
  if (pos > 1 || pos != neg) return nullptr;

  Graph *copy = copy_graph(g);
  unsigned *result = malloc((m + 1) * sizeof(unsigned));
  if (!copy || !result) {
    delete_graph(copy);
    free(result);
    return nullptr;
  }

  unsigned stack[m + 1], top = 0, idx = m + 1;
  stack[top++] = start;
  while (top > 0) {
    unsigned v = stack[top - 1];
    if (copy->edges[v]) {
      unsigned next = copy->edges[v]->destination;
      delete_first_directed_edge(copy, v, next);
      stack[top++] = next;
    } else {
      result[--idx] = stack[--top];
    }
  }
  delete_graph(copy);

  if (idx != 0) {
    free(result);
    return nullptr;
  }
  *length = m + 1;
  return result;
}

[[nodiscard]] unsigned *get_shortest_path(const Graph *g, unsigned u, unsigned v) {
  if (!g || u >= g->size || v >= g->size) return nullptr;
  double *distances = calculateBellmanFord(g, u);
  if (!distances) return nullptr;
  if (!isfinite(distances[v])) {
    free(distances);
    return nullptr;
  }
  unsigned stack[g->size], count = 0, current = v;
  stack[count++] = current;
  while (current != u && count < g->size) {
    bool found = false;
    for (unsigned previous = 0; previous < g->size && !found; previous++)
      for (Edge *e = g->edges[previous]; e; e = e->next)
        if (e->destination == current && distances[previous] + e->weight == distances[current]) {
          current = previous;
          stack[count++] = current;
          found = true;
          break;
        }
    if (!found) {
      free(distances);
      return nullptr;
    }
  }
  free(distances);
  if (current != u) return nullptr;
  unsigned *path = malloc(count * sizeof(unsigned));
  if (!path) return nullptr;
  for (unsigned i = 0; i < count; i++) path[i] = stack[count - 1 - i];
  return path;
}

[[nodiscard]] unsigned *find_isomorphic_mapping(const Graph *g1, const Graph *g2) {
  if (!is_valid(g1) || !is_valid(g2) || g1->size != g2->size) return nullptr;
  unsigned *mapping = malloc(g1->size * sizeof(unsigned));
  if (!mapping) return nullptr;
  for (unsigned v = 0; v < g1->size; v++) mapping[v] = v;
  do {
    if (is_isomorphism(g1, g2, mapping)) return mapping;
  } while (next_permutation(g1->size, mapping));
  free(mapping);
  return nullptr;
}



[[nodiscard]] unsigned **create_unweighted_adjacency_matrix(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  unsigned **matrix = allocate_unsigned_zero_matrix(g->size, g->size);
  if (!matrix) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        matrix[v][e->destination] += 1;
  return matrix;
}

[[nodiscard]] unsigned **calculate_all_pairs_unweighted_distances(const Graph *g) {
  if (!g) return nullptr;
  unsigned **distances = malloc(g->size * sizeof(unsigned *));
  if (!distances) return nullptr;
  for (unsigned v = 0; v < g->size; v++) distances[v] = calculateUnweightedDistances(g, v);
  for (unsigned u = 0; u < g->size; u++)
    if (!distances[u]) {
      for (unsigned v = 0; v < g->size; v++) free(distances[v]);
      free(distances);
      return nullptr;
    }
  return distances;
}

[[nodiscard]] unsigned **find_minimal_automorphism_generators(const Graph *g) {
  unsigned n = getSize(g), total = count_automorphisms(g);
  if (n == 0 || total == 0) return nullptr;
  unsigned **gen = calloc(total + 1, sizeof(unsigned *));
  if (!gen) return nullptr;
  unsigned sub[total][n], p[n], prod[n], sub_sz = 1, num_gen = 0;
  for (unsigned i = 0; i < n; i++) p[i] = sub[0][i] = i;
  while (next_permutation(n, p)) {
    if (!is_automorphism(g, p)) continue;
    bool in_sub = false;
    for (unsigned s = 0; s < sub_sz && !in_sub; s++) in_sub = equal_unsigned_arrays(n, p, sub[s]);
    if (in_sub) continue;
    if (!(gen[num_gen] = malloc(n * sizeof(unsigned)))) {
      for (unsigned j = 0; j < num_gen; j++) free(gen[j]);
      free(gen);
      return nullptr;
    }
    for (unsigned i = 0; i < n; i++) gen[num_gen][i] = p[i];
    num_gen++;
    for (unsigned s = 0; s < sub_sz; s++)
      for (unsigned r = 0; r < num_gen; r++) {
        for (unsigned i = 0; i < n; i++) prod[i] = sub[s][gen[r][i]];
        bool exists = false;
        for (unsigned t = 0; t < sub_sz && !exists; t++) exists = equal_unsigned_arrays(n, prod, sub[t]);
        if (!exists) {
          for (unsigned i = 0; i < n; i++) sub[sub_sz][i] = prod[i];
          sub_sz++;
        }
      }
  }
  return gen;
}

double getMinimumWeight(const Graph *g) {
  if (!g || !g->edges) return INFINITY;
  double minimum = INFINITY;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->weight < minimum)
        minimum = e->weight;
  return minimum;
}

double getMaximumWeight(const Graph *g) {
  if (!g || !g->edges) return -INFINITY;
  double maximum = -INFINITY;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->weight > maximum)
        maximum = e->weight;
  return maximum;
}

double sumWeights(const Graph *g) {
  if (!g || !g->edges) return 0;
  double sum = 0;
  double low = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next) {
      double term = e->weight + low;
      double high = sum + term;
      low = term - (high - sum);
      sum = high;
    }
  return sum;
}

double calculateWeightedRadius(const Graph *g) {
  if (!g) return INFINITY;
  double radius = INFINITY;
  for (unsigned v = 0; v < g->size; v++) {
    double eccentricity = calculateWeightedEccentricity(g, v);
    if (eccentricity < radius)
      radius = eccentricity;
  }
  return radius;
}

double calculateWeightedDiameter(const Graph *g) {
  if (!g) return -INFINITY;
  double diameter = -INFINITY;
  for (unsigned v = 0; v < g->size; v++) {
    double eccentricity = calculateWeightedEccentricity(g, v);
    if (eccentricity > diameter)
      diameter = eccentricity;
  }
  return diameter;
}

double calculate_density(const Graph *g) {
  if (!g || g->size < 2) return 0;
  return (double)count_directed_edges(g) / g->size / (g->size - 1);
}

double calculateAverageClusteringCoefficient(const Graph *g) {
  if (!g || g->size == 0) return 0;
  double sum = 0;
  double low = 0;
  for (unsigned v = 0; v < g->size; v++) {
    double term = calculateLocalClusteringCoefficient(g, v) + low;
    double high = sum + term;
    low = term - (high - sum);
    sum = high;
  }
  return sum / g->size;
}

double calculate_directed_weighted_girth(const Graph *g) {
  double **d = calculate_all_pairs_weighted_distances(g);
  if (!d) return INFINITY;
  double girth = INFINITY;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size)
        girth = fmin(girth, e->weight + d[e->destination][u]);
  free_matrix(g->size, d);
  return girth < 0 ? -INFINITY : girth;
}

double calculate_undirected_weighted_girth(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return INFINITY;
  double minimum = INFINITY;
  for (unsigned start = 0; start < g->size; start++) {
    double distances[g->size];
    unsigned parent[g->size];
    bool visited[g->size] = {};
    for (unsigned v = 0; v < g->size; v++) {
      distances[v] = INFINITY;
      parent[v] = UINT_MAX;
    }
    distances[start] = 0;
    while (true) {
      unsigned u = UINT_MAX;
      double best = INFINITY;
      for (unsigned v = 0; v < g->size; v++)
        if (!visited[v] && distances[v] < best) {
          best = distances[v];
          u = v;
        }
      if (u == UINT_MAX) break;
      visited[u] = true;
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination != parent[u]) {
          if (visited[e->destination])
            minimum = fmin(minimum, distances[u] + distances[e->destination] + e->weight);
          else if (distances[u] + e->weight < distances[e->destination]) {
            distances[e->destination] = distances[u] + e->weight;
            parent[e->destination] = u;
          }
        }
    }
  }
  return minimum;
}

double calculate_ford_fulkerson_min_cut(const Graph *g) {
  if (!is_valid(g) || g->size < 2) return 0;
  double cut = INFINITY;
  for (unsigned v = 1; v < g->size; v++) {
    cut = fmin(cut, calculate_edmonds_karp_maximum_flow(g, 0, v));
    cut = fmin(cut, calculate_edmonds_karp_maximum_flow(g, v, 0));
  }
  return cut;
}

double calculate_stoer_wagner_min_cut(const Graph *g) {
  if (!is_valid(g) || g->size < 2) return 0;
  double w[g->size][g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      w[v][e->destination] += e->weight;
  bool active[g->size];
  for (unsigned v = 0; v < g->size; v++) active[v] = true;
  double cut = INFINITY;
  for (unsigned remaining = g->size; remaining > 1; remaining--) {
    double distance[g->size] = {};
    bool added[g->size] = {};
    unsigned previous = 0, current = 0;
    for (unsigned step = 0; step < remaining; step++) {
      unsigned best = UINT_MAX;
      for (unsigned v = 0; v < g->size; v++)
        if (active[v] && !added[v] && (best == UINT_MAX || distance[v] > distance[best]))
          best = v;
      added[best] = true;
      previous = current;
      current = best;
      for (unsigned v = 0; v < g->size; v++)
        if (active[v] && !added[v])
          distance[v] += w[current][v];
    }
    if (distance[current] < cut) cut = distance[current];
    active[current] = false;
    for (unsigned v = 0; v < g->size; v++)
      if (active[v] && v != previous) {
        w[previous][v] += w[current][v];
        w[v][previous] += w[v][current];
      }
  }
  return cut;
}

double calculate_brute_force_min_cut(const Graph *g) {
  if (!is_valid(g) || g->size < 2) return 0;
  double minimum = INFINITY;
  bool side[g->size] = {};
  while (next_subset(g->size, side)) {
    if (count_subset_elements(g->size, side) == g->size) break;
    double cut = 0;
    for (unsigned u = 0; u < g->size; u++)
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (side[u] && !side[e->destination])
          cut += e->weight;
    if (cut < minimum) minimum = cut;
  }
  return minimum;
}

double calculate_min_cut(const Graph *g) {
  return calculate_ford_fulkerson_min_cut(g);
}

double calculate_graph_energy(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0.0;
  double A[g->size][g->size], evals[g->size];
  fill_weighted_adjacency_matrix(g, g->size, A);
  jacobi_eigenvalues(g->size, A, evals);
  double energy = 0.0;
  for (unsigned i = 0; i < g->size; i++) energy += fabs(evals[i]);
  return energy;
}

double calculate_estrada_index(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0.0;
  unsigned n = g->size;
  double A[n][n], evals[n];
  fill_weighted_adjacency_matrix(g, n, A);
  jacobi_eigenvalues(n, A, evals);
  double index = 0.0;
  for (unsigned i = 0; i < n; i++) index += exp(evals[i]);
  return index;
}

double calculate_natural_connectivity(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0.0;
  double A[g->size][g->size], evals[g->size];
  fill_weighted_adjacency_matrix(g, g->size, A);
  jacobi_eigenvalues(g->size, A, evals);
  double sum = 0.0;
  for (unsigned i = 0; i < g->size; i++) sum += exp(evals[i]);
  return log(sum / (double)g->size);
}

double calculateAssortativityCoefficient(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  double degree[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        degree[v]++;
  double a = 0, b = 0, c = 0, m = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        a += degree[v] * degree[e->destination];
        b += degree[v] + degree[e->destination];
        c += degree[v] * degree[v] + degree[e->destination] * degree[e->destination];
        m++;
      }
  double denominator = m * c / 2 - b * b / 4;
  return denominator != 0 ? (m * a - b * b / 4) / denominator : 0;
}

double calculate_algebraic_connectivity(const Graph *g) {
  if (!g || g->size < 2 || !g->edges) return 0;
  double L[g->size][g->size], evals[g->size];
  fill_laplacian_matrix(g, g->size, L);
  jacobi_eigenvalues(g->size, L, evals);
  return evals[1];
}

double calculate_global_efficiency(const Graph *g) {
  if (!g || g->size < 2) return 0;
  double **distance = calculate_all_pairs_weighted_distances(g);
  if (!distance) return 0;
  double sum = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v)
        sum += 1 / distance[u][v];
  free_matrix(g->size, distance);
  return sum / g->size / (g->size - 1);
}

double calculate_effective_graph_resistance(const Graph *g) {
    if (!is_valid(g) || g->size <= 1) return 0.0;

    unsigned n = g->size;
    double L[n][n], evals[n];
    fill_laplacian_matrix(g, n, L);
    jacobi_eigenvalues(n, L, evals);

    unsigned zero_count = 0;
    double inv_sum = 0.0;
    for (unsigned i = 0; i < n; i++) {
        if (evals[i] <= 1e-9) {
            zero_count++;
        } else {
            inv_sum += 1.0 / evals[i];
        }
    }

    if (zero_count > 1) return INFINITY;

    return (double)n * inv_sum;
}

double calculateRandicIndex(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  unsigned degrees[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        degrees[v]++;
  double randic_index = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size && v < e->destination && degrees[v] > 0 && degrees[e->destination] > 0)
        randic_index += 1 / sqrt((double)degrees[v] * degrees[e->destination]);
  return randic_index;
}

double calculateZagrebIndex(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  double sum = 0;
  for (unsigned v = 0; v < g->size; v++) {
    unsigned degree = 0;
    for (Edge *e = g->edges[v]; e; e = e->next) degree++;
    sum += (double)degree * degree;
  }
  return sum;
}

double calculateSecondZagrebIndex(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  double sum = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size) {
        unsigned degree_u = 0;
        for (Edge *e_u = g->edges[u]; e_u; e_u = e_u->next) degree_u++;
        unsigned degree_v = 0;
        for (Edge *e_v = g->edges[e->destination]; e_v; e_v = e_v->next) degree_v++;
        sum += (double)degree_u * degree_v;
      }
  return sum / 2;
}

double calculate_percolation_threshold(const Graph *g) {
  if (!is_valid(g) || g->size <= 1) return NAN;
  unsigned total_edges = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (v < e->destination) total_edges++;
  if (total_edges == 0) return NAN;
  unsigned from[total_edges], to[total_edges], order[total_edges];
  unsigned idx = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (v < e->destination) {
        from[idx] = v;
        to[idx] = e->destination;
        order[idx] = idx;
        idx++;
      }
  const unsigned trials = 1000;
  double sum = 0.0;
  unsigned parent[g->size], rank[g->size];
  for (unsigned t = 0; t < trials; t++) {
    for (unsigned i = total_edges - 1; i > 0; i--) {
      unsigned j = (unsigned)rand() % (i + 1);
      unsigned tmp = order[i];
      order[i] = order[j];
      order[j] = tmp;
    }
    for (unsigned v = 0; v < g->size; v++) {
      parent[v] = v;
      rank[v] = 0;
    }
    unsigned largest = 1, added = 0;
    for (unsigned i = 0; i < total_edges; i++) {
      unsigned a = from[order[i]], b = to[order[i]];
      while (parent[a] != a) a = parent[a] = parent[parent[a]];
      while (parent[b] != b) b = parent[b] = parent[parent[b]];
      added++;
      if (a != b) {
        if (rank[a] < rank[b]) {
          unsigned tmp = a;
          a = b;
          b = tmp;
        }
        parent[b] = a;
        rank[a] += rank[b] == rank[a];
        unsigned comp_size = 0;
        for (unsigned v = 0; v < g->size; v++) {
          unsigned r = v;
          while (parent[r] != r) r = parent[r];
          if (r == a) comp_size++;
        }
        if (comp_size > largest) largest = comp_size;
      }
      if (largest * 2 > g->size) break;
    }
    sum += (double)added / total_edges;
  }
  return sum / trials;
}

double calculateCorePeripheralScore(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  double degrees[g->size] = {};
  double total_weight = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        degrees[v] += e->weight;
        total_weight += e->weight;
      }
  double average_degree = total_weight / g->size;
  bool is_core[g->size];
  for (unsigned v = 0; v < g->size; v++) is_core[v] = degrees[v] > average_degree;
  double score = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        double ideal_weight = 0;
        if (is_core[v] && is_core[e->destination]) {
          ideal_weight = 1;
        } else if (is_core[v] || is_core[e->destination]) {
          ideal_weight = 0.5;
        }
        score += 1 - fabs(e->weight - ideal_weight);
      }
  return score;
}

double calculate_symmetry_ratio(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0.0;
  unsigned n = g->size;
  double A[n][n], evals[n];
  fill_weighted_adjacency_matrix(g, n, A);
  qr_real_eigenvalues(n, A, evals);
  unsigned unique_count = 0;
  for (unsigned v = 0; v < n; v++)
    if (v == 0 || fabs(evals[v] - evals[v - 1]) >= 1e-4)
      unique_count++;
  return (double)unique_count / n;
}

double calculate_vulnerability_index(const Graph *g) {
  if (!g || g->size <= 1) return NAN;
  double base = calculate_global_efficiency(g);
  bool keep[g->size];
  for (unsigned v = 0; v < g->size; v++) keep[v] = true;
  double maximum = 0;
  for (unsigned v = 0; v < g->size; v++) {
    keep[v] = false;
    Graph *sub = create_induced_subgraph(g, keep);
    double eff = sub ? calculate_global_efficiency(sub) : 0;
    delete_graph(sub);
    double vulnerability = 1 - eff / base;
    if (vulnerability > maximum) maximum = vulnerability;
    keep[v] = true;
  }
  return maximum;
}

double calculate_graph_tenacity(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  bool kept[g->size] = {};
  double minimum = INFINITY;
  while (next_subset(g->size, kept)) {
    Graph *sub = create_induced_subgraph(g, kept);
    if (!sub) continue;
    unsigned components = count_components(sub);
    if (components > 1) {
      unsigned removed = g->size - count_subset_elements(g->size, kept);
      double score = ((double)removed + calculate_maximum_component_size(sub)) / components;
      if (score < minimum) minimum = score;
    }
    delete_graph(sub);
  }
  return minimum;
}

double calculate_scattering_number(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  bool kept[g->size] = {};
  double scattering = -INFINITY;
  while (next_subset(g->size, kept)) {
    Graph *sub = create_induced_subgraph(g, kept);
    if (!sub) continue;
    unsigned components = count_components(sub);
    delete_graph(sub);
    if (components > 1) {
      double score = (double)components - (g->size - count_subset_elements(g->size, kept));
      if (score > scattering) scattering = score;
    }
  }
  return scattering;
}

double calculate_balaban_j_index(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return 0;
  double **d = calculate_all_pairs_weighted_distances(g);
  if (!d) return 0;
  double D[g->size] = {}, M = 0, sum = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      D[u] += d[u][v];
  free_matrix(g->size, d);
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u < e->destination && e->destination < g->size) {
        M++;
        sum += 1 / sqrt(D[u] * D[e->destination]);
      }
  return M + 2 <= g->size ? 0 : M / (M - g->size + 2) * sum;
}

double calculate_harary_index(const Graph *g) {
  if (!is_valid(g) || g->size < 2) return 0.0;

  unsigned **distances = calculate_all_pairs_unweighted_distances(g);
  if (!distances) return 0.0;

  double sum = 0.0;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = u + 1; v < g->size; v++)
      if (distances[u][v] > 0 && distances[u][v] != UINT_MAX)
        sum += 1.0 / (double)distances[u][v];

  free_unsigned_matrix(g->size, distances);
  return sum;
}

double calculate_von_neumann_entropy(const Graph *g) {
  if (!is_valid(g) || g->size <= 1) return 0.0;

  Graph *sym = createUndirected(g);
  if (!sym) return 0.0;

  unsigned n = sym->size;
  double L[n][n], evals[n];
  fill_laplacian_matrix(sym, n, L);
  delete_graph(sym);

  double trace = compute_matrix_trace(n, L);
  if (trace <= 1e-12) return 0.0;

  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++)
      L[u][v] /= trace;

  jacobi_eigenvalues(n, L, evals);

  double entropy = 0.0;
  for (unsigned i = 0; i < n; i++)
    if (evals[i] > 1e-12)
      entropy -= evals[i] * log(evals[i]);

  return entropy;
}

double calculate_tsp_tour_weight(const Graph *g) {
  unsigned *tour = find_tsp_tour(g);
  if (!tour) return INFINITY;
  double weight = 0;
  for (unsigned i = 0; i < g->size; i++) {
    double edge_min = INFINITY;
    for (Edge *e = g->edges[tour[i]]; e; e = e->next)
      if (e->destination == tour[i + 1] && e->weight < edge_min)
        edge_min = e->weight;
    weight += edge_min;
  }
  free(tour);
  return weight;
}

static bool can_bfold_color_rec(
  const Graph *g, unsigned v, unsigned slot, unsigned b, unsigned colors, unsigned assigned[g->size][b])
{
  if (v == g->size) return true;
  unsigned start = slot == 0 ? 0 : assigned[v][slot - 1] + 1;
  for (unsigned c = start; c + (b - slot) <= colors; c++) {
    bool conflict = false;
    for (unsigned u = 0; u < v && !conflict; u++)
      if (has_directed_edge(g, u, v) || has_directed_edge(g, v, u))
        for (unsigned j = 0; j < b; j++)
          if (assigned[u][j] == c) {
            conflict = true;
            break;
          }
    if (!conflict) {
      assigned[v][slot] = c;
      unsigned next_v = slot + 1 == b ? v + 1 : v;
      unsigned next_slot = slot + 1 == b ? 0 : slot + 1;
      if (can_bfold_color_rec(g, next_v, next_slot, b, colors, assigned)) return true;
    }
  }
  return false;
}

double calculate_fractional_chromatic_number(const Graph *g) {
  if (!is_valid(g)) return -1.0;
  if (g->size == 0) return 0.0;
  if (has_self_loops(g)) return INFINITY;

  unsigned max_b = calculate_hadamard_denominator_bound(g->size);
  double best = calculate_chromatic_number(g);
  for (unsigned b = 2; b <= max_b; b++) {
    unsigned assigned[g->size][b];
    unsigned upper = (unsigned)ceil(best * b - 1e-12);
    for (unsigned colors = b; colors < upper; colors++)
      if (can_bfold_color_rec(g, 0, 0, b, colors, assigned)) {
        best = (double)colors / b;
        break;
      }
  }
  return best;
}

double calculate_fractional_chromatic_index(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g)) return -1.0;
  if (g->size == 0) return 0.0;
  if (has_self_loops(g)) return INFINITY;

  Graph *line = createUndirectedLine(g);
  if (!line) return -1.0;

  double result = calculate_fractional_chromatic_number(line);
  delete_graph(line);
  return result;
}

static bool can_assign_clique_weights_rec(
  const Graph *g, unsigned v, unsigned remaining, unsigned b, unsigned weights[g->size])
{
  if (v == g->size) return remaining == 0;
  unsigned start = v + 1 == g->size ? remaining : 0;
  for (unsigned w = start; w <= remaining; w++) {
    weights[v] = w;
    bool valid = true;
    bool subset[g->size] = {};
    while (valid && next_subset(v + 1, subset))
      if (isIndependentSet(g, subset)) {
        unsigned sum = 0;
        for (unsigned i = 0; i <= v; i++)
          if (subset[i])
            sum += weights[i];
        if (sum > b) valid = false;
      }
    if (valid && can_assign_clique_weights_rec(g, v + 1, remaining - w, b, weights))
      return true;
  }
  return false;
}

double calculate_fractional_clique_number(const Graph *g) {
  if (!is_valid(g)) return -1.0;
  if (g->size == 0) return 0.0;
  if (has_self_loops(g)) return INFINITY;

  unsigned max_b = calculate_hadamard_denominator_bound(g->size);
  double best = calculate_clique_number(g);
  unsigned weights[g->size];
  for (unsigned b = 2; b <= max_b; b++) {
    unsigned lower = (unsigned)floor(best * b + 1e-12) + 1;
    for (unsigned k = lower; k <= g->size * b; k++) {
      if (can_assign_clique_weights_rec(g, 0, k, b, weights))
        best = (double)k / b;
      else
        break;
    }
  }
  return best;
}

double calculate_spectral_radius(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0.0;

  double complex *spectrum = calculate_adjacency_spectrum(g);
  if (!spectrum) return 0.0;

  double radius = 0.0;
  for (unsigned v = 0; v < g->size; v++) {
    double mag = cabs(spectrum[v]);
    if (mag > radius) radius = mag;
  }

  free(spectrum);
  return radius;
}

double calculate_laplacian_spectral_radius(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0.0;

  double *spectrum = calculate_laplacian_spectrum(g);
  if (!spectrum) return 0.0;

  double max_eigenvalue = spectrum[0];
  for (unsigned i = 1; i < g->size; i++)
    if (spectrum[i] > max_eigenvalue)
      max_eigenvalue = spectrum[i];

  free(spectrum);
  return max_eigenvalue;
}

double calculate_average_degree(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return 0.0;

  double total_degree = 0.0;
  for (unsigned v = 0; v < g->size; v++)
    total_degree += (double)getDegree(g, v);

  return total_degree / (double)g->size;
}

double calculate_laplacian_energy(const Graph *g) {
    if (!is_valid(g) || g->size == 0) return 0.0;

    unsigned n = g->size;
    double L[n][n], evals[n];
    fill_laplacian_matrix(g, n, L);

    double avg_deg = compute_matrix_trace(n, L) / (double)n;
    jacobi_eigenvalues(n, L, evals);

    double energy = 0.0;
    for (unsigned i = 0; i < n; i++) {
        energy += fabs(evals[i] - avg_deg);
    }

    return energy;
}

double calculate_kirchhoff_index(const Graph *g) {
    if (!is_valid(g) || g->size <= 1) return 0.0;

    unsigned n = g->size;
    double L[n][n], evals[n];
    fill_laplacian_matrix(g, n, L);
    jacobi_eigenvalues(n, L, evals);

    unsigned zero_count = 0;
    double inv_sum = 0.0;
    for (unsigned i = 0; i < n; i++) {
        if (evals[i] <= 1e-9) {
            zero_count++;
        } else {
            inv_sum += 1.0 / evals[i];
        }
    }

    if (zero_count > 1) return INFINITY;

    return (double)n * inv_sum;
}

double calculate_sombor_index(const Graph *g) {
  if (!is_simple_undirected(g)) return 0.0;

  double sum = 0.0;
  for (unsigned u = 0; u < g->size; u++) {
    double du = (double)get_out_degree(g, u);
    for (const Edge *e = g->edges[u]; e; e = e->next) {
      unsigned v = e->destination;
      if (u < v) {
        double dv = (double)get_out_degree(g, v);
        sum += hypot(du, dv);
      }
    }
  }
  return sum;
}

double calculate_resistance_diameter(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g)) return NAN;
  if (g->size <= 1) return 0.0;
  if (!is_connected(g)) return INFINITY;

  double max_resistance = 0.0;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = u + 1; v < g->size; v++) {
      double r = calculate_resistance_distance(g, u, v);
      if (r > max_resistance)
        max_resistance = r;
    }

  return max_resistance;
}

double calculate_hyper_wiener_index(const Graph *g) {
    if (g->size == 0) return 0.0;

    unsigned n = g->size;
    unsigned **dist = calculate_all_pairs_unweighted_distances(g);
    double sum = 0.0;

    for (unsigned u = 0; u < n; u++) {
        for (unsigned v = u + 1; v < n; v++) {
            if (dist[u][v] != UINT_MAX) {
                double d = (double)dist[u][v];
                sum += d + d * d;
            }
        }
    }

    free_unsigned_matrix(n, dist);
    return 0.5 * sum;
}

double calculate_schultz_index(const Graph *g) {
    if (g->size == 0) return 0.0;

    unsigned n = g->size;
    unsigned **dist = calculate_all_pairs_unweighted_distances(g);
    double sum = 0.0;

    for (unsigned u = 0; u < n; u++) {
        unsigned deg_u = get_out_degree(g, u);
        for (unsigned v = u + 1; v < n; v++) {
            if (dist[u][v] != UINT_MAX) {
                unsigned deg_v = get_out_degree(g, v);
                sum += (double)(deg_u + deg_v) * (double)dist[u][v];
            }
        }
    }

    free_unsigned_matrix(n, dist);
    return sum;
}

double calculate_gutman_index(const Graph *g) {
    if (g->size == 0) return 0.0;

    unsigned n = g->size;
    unsigned **dist = calculate_all_pairs_unweighted_distances(g);
    double sum = 0.0;

    for (unsigned u = 0; u < n; u++) {
        unsigned deg_u = get_out_degree(g, u);
        for (unsigned v = u + 1; v < n; v++) {
            if (dist[u][v] != UINT_MAX) {
                unsigned deg_v = get_out_degree(g, v);
                sum += (double)deg_u * (double)deg_v * (double)dist[u][v];
            }
        }
    }

    free_unsigned_matrix(n, dist);
    return sum;
}



double calculateWeightedEccentricity(const Graph *g, unsigned v) {
  if (!g || v >= g->size) return -INFINITY;
  double *distance = calculate_weighted_distances(g, v);
  if (!distance) return -INFINITY;
  double eccentricity = -INFINITY;
  for (unsigned u = 0; u < g->size; u++)
    if (distance[u] > eccentricity)
      eccentricity = distance[u];
  free(distance);
  return eccentricity;
}

double getNormalizedInDegree(const Graph *g, unsigned v) {
  if (!g || g->size < 2) return 0;
  return (double)getInDegree(g, v) / (g->size - 1);
}

double getNormalizedOutDegree(const Graph *g, unsigned v) {
  if (!g || g->size < 2) return 0;
  return (double)get_out_degree(g, v) / (g->size - 1);
}

double calculateLocalClusteringCoefficient(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size || get_out_degree(g, v) < 2) return 0;
  unsigned edges = 0;
  for (Edge *e1 = g->edges[v]; e1; e1 = e1->next)
    for (Edge *e2 = g->edges[v]; e2; e2 = e2->next)
      if (has_directed_edge(g, e1->destination, e2->destination))
        edges++;
  return (double)edges / get_out_degree(g, v) / (get_out_degree(g, v) - 1);
}

double sum_in_weights(const Graph *g, unsigned u) {
  if (!g || !g->edges) return 0;
  double total = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination == u)
        total += e->weight;
  return total;
}

double sum_out_weights(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return 0;
  double total = 0;
  for (Edge *e = g->edges[v]; e; e = e->next)
    total += e->weight;
  return total;
}

double calculate_vertex_flow_vitality(const Graph *g, unsigned v) {
  if (!g || g->size < 2 || !g->edges || v >= g->size) return 0;
  double orig_flow = calculate_edmonds_karp_maximum_flow(g, 0, g->size - 1);
  if (v == 0 || v == g->size - 1) return orig_flow;
  Graph *copy = copy_graph(g);
  if (!copy) return 0;
  deleteIncomingEdges(copy, v);
  deleteOutgoingEdges(copy, v);
  double mod_flow = calculate_edmonds_karp_maximum_flow(copy, 0, g->size - 1);
  delete_graph(copy);
  return orig_flow - mod_flow;
}

double calculate_burts_constraint(const Graph *g, unsigned u) {
  if (!g || !g->edges || u >= g->size) return 0;
  double sum = 0;
  for (unsigned v = 0; v < g->size; v++) {
    double p = calculate_direct_investment(g, u, v) + calculate_indirect_investment(g, u, v);
    sum += p * p;
  }
  return sum;
}

double calculate_local_efficiency(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return 0;
  bool neighbor[g->size] = {};
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination != v && e->destination < g->size)
      neighbor[e->destination] = true;
  Graph *subgraph = create_induced_subgraph(g, neighbor);
  if (!subgraph) return 0;
  double efficiency = calculate_global_efficiency(subgraph);
  delete_graph(subgraph);
  return efficiency;
}

double get_first_edge_weight(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return INFINITY;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination == v)
      return e->weight;
  return INFINITY;
}

double get_minimum_edge_weight(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size || v >= g->size) return INFINITY;
  double minimum = INFINITY;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination == v && e->weight < minimum)
      minimum = e->weight;
  return minimum;
}

double sum_edge_weights(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size) return 0;
  double sum = 0;
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination == v)
      sum += e->weight;
  return sum;
}

double calculate_weighted_distance(const Graph *g, unsigned u, unsigned v) {
  if (!g || u >= g->size || v >= g->size) return INFINITY;
  double *distances = calculateBellmanFord(g, u);
  if (!distances) return INFINITY;
  double d = distances[v];
  free(distances);
  return d;
}

double calculate_edmonds_karp_maximum_flow(const Graph *g, unsigned source, unsigned sink) {
  if (!is_valid(g) || source >= g->size || sink >= g->size || source == sink) return 0;
  double capacity[g->size][g->size] = {};
  double flow[g->size][g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next) {
      if (e->weight < 0) return NAN;
      capacity[v][e->destination] += e->weight;
    }
  double max_flow = 0;
  while (true) {
    unsigned parent[g->size], queue[g->size], head = 0, tail = 0;
    for (unsigned v = 0; v < g->size; v++) parent[v] = UINT_MAX;
    parent[source] = source;
    queue[tail++] = source;
    while (head < tail && parent[sink] == UINT_MAX) {
      unsigned u = queue[head++];
      for (unsigned v = 0; v < g->size; v++)
        if (parent[v] == UINT_MAX && capacity[u][v] - flow[u][v] > 0) {
          parent[v] = u;
          queue[tail++] = v;
        }
    }
    if (parent[sink] == UINT_MAX) break;
    double bottleneck = INFINITY;
    for (unsigned v = sink; v != source; v = parent[v])
      bottleneck = fmin(bottleneck, capacity[parent[v]][v] - flow[parent[v]][v]);
    for (unsigned v = sink; v != source; v = parent[v]) {
      flow[parent[v]][v] += bottleneck;
      flow[v][parent[v]] -= bottleneck;
    }
    max_flow += bottleneck;
  }
  return max_flow;
}

double calculate_direct_investment(const Graph *g, unsigned u, unsigned v) {
  if (u == v) return 0;
  double total = sum_out_weights(g, u);
  return total > 0 ? sum_edge_weights(g, u, v) / total : 0;
}

double calculate_indirect_investment(const Graph *g, unsigned u, unsigned v) {
  if (!g || !g->edges || u >= g->size) return 0;
  double sum = 0;
  for (unsigned w = 0; w < g->size; w++)
    sum += calculate_direct_investment(g, u, w) * calculate_direct_investment(g, w, v);
  return sum;
}

double calculate_hitting_time(const Graph *g, unsigned start, unsigned target) {
  if (!g || start >= g->size || target >= g->size) return NAN;
  if (start == target) return 0.0;
  if (!has_path(g, start, target)) return INFINITY;

  unsigned m = g->size - 1;
  double A[m][m], b[m], x[m];

  for (unsigned i = 0; i < m; i++) {
    b[i] = 1.0;
    for (unsigned j = 0; j < m; j++) A[i][j] = (i == j) ? 1.0 : 0.0;
  }

  for (unsigned u = 0; u < g->size; u++) {
    if (u == target) continue;
    unsigned i = (u < target) ? u : u - 1;
    double deg = get_out_degree(g, u);
    for (Edge *e = g->edges[u]; e; e = e->next) {
      if (e->destination != target) {
        unsigned j = (e->destination < target) ? e->destination : e->destination - 1;
        A[i][j] -= 1.0 / deg;
      }
    }
  }

  if (!solve_linear_system(m, A, b, x)) return INFINITY;
  return x[(start < target) ? start : start - 1];
}

double calculate_commute_time(const Graph *g, unsigned u, unsigned v) {
  return calculate_hitting_time(g, u, v) + calculate_hitting_time(g, v, u);
}

double calculate_cosine_similarity(const Graph *g, unsigned u, unsigned v) {
  if (!g || g->size == 0 || !g->edges || u >= g->size || v >= g->size) return NAN;
  double prof_u[g->size] = {};
  double prof_v[g->size] = {};
  for (Edge *e = g->edges[u]; e; e = e->next)
    if (e->destination < g->size)
      prof_u[e->destination] += e->weight;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination < g->size)
      prof_v[e->destination] += e->weight;
  double dot = 0;
  double norm_u = 0;
  double norm_v = 0;
  for (unsigned w = 0; w < g->size; w++) {
    dot += prof_u[w] * prof_v[w];
    norm_u += prof_u[w] * prof_u[w];
    norm_v += prof_v[w] * prof_v[w];
  }
  double denom = sqrt(norm_u) * sqrt(norm_v);
  return denom == 0 ? NAN : dot / denom;
}

double calculate_resistance_distance(const Graph *g, unsigned u, unsigned v) {
  if (!is_valid(g) || !is_undirected(g)) return NAN;
  unsigned n = g->size;
  if (u >= n || v >= n) return NAN;
  if (u == v) return 0.0;
  if (!has_path(g, u, v)) return INFINITY;

  // Build M = L + (1 / n) * J so that M^(-1) = L^+ + (1 / n) * J
  double M[n][n];
  fill_laplacian_matrix(g, n, M);
  double shift = 1.0 / (double)n;
  for (unsigned i = 0; i < n; i++)
    for (unsigned j = 0; j < n; j++)
      M[i][j] += shift;

  // Solve M * x = e_u - e_v; then R_uv = (e_u - e_v)^T L^+ (e_u - e_v) = x[u] - x[v]
  double b[n], x[n];
  for (unsigned i = 0; i < n; i++) b[i] = 0.0;
  b[u] = 1.0;
  b[v] = -1.0;

  if (!solve_linear_system(n, M, b, x)) return NAN;
  return x[u] - x[v];
}

double calculateSubgraphDensity(const Graph *g, const bool *set) {
  if (!g || !g->edges || !set) return 0;
  unsigned vertices = 0;
  unsigned edges = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (set[v]) {
      vertices++;
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination < g->size && set[e->destination])
          edges++;
    }
  if (vertices < 2) return 0;
  return (double)edges / vertices / (vertices - 1);
}

double calculateConductance(const Graph *g, const bool *set) {
  if (!g || g->size == 0 || !g->edges || !set) return 0;
  double cut_weight = 0, volume_set = 0, volume_complement = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size) {
        if (set[u])
          volume_set += e->weight;
        else
          volume_complement += e->weight;
        if (set[u] && !set[e->destination]) cut_weight += e->weight;
      }
  double min_volume = volume_set <= volume_complement ? volume_set : volume_complement;
  if (min_volume == 0) return 0;
  return cut_weight / min_volume;
}

double calculateNormalizedCut(const Graph *g, const bool *set) {
  if (!g || g->size == 0 || !g->edges || !set) return 0;
  double volume_a = 0;
  double volume_b = 0;
  double cut_weight = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size) {
        if (set[v]) volume_a += e->weight;
        else volume_b += e->weight;
        if (set[e->destination]) volume_a += e->weight;
        else volume_b += e->weight;
        if (set[v] != set[e->destination]) cut_weight += e->weight;
      }
  double term_a = volume_a > 0 ? cut_weight / volume_a : 0;
  double term_b = volume_b > 0 ? cut_weight / volume_b : 0;
  return term_a + term_b;
}

double calculate_modularity(const Graph *g, const unsigned *community) {
  if (!is_valid(g) || g->size == 0 || !community) return NAN;
  unsigned max_comm = 0;
  for (unsigned v = 0; v < g->size; v++)
    if (community[v] > max_comm) max_comm = community[v];
  if (max_comm >= g->size) return NAN;
  double degree[g->size] = {};
  double total_weight = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next) {
      degree[v] += e->weight;
      total_weight += e->weight;
    }
  if (total_weight == 0) return NAN;
  double internal[max_comm + 1] = {};
  double total_deg[max_comm + 1] = {};
  for (unsigned v = 0; v < g->size; v++) {
    unsigned c = community[v];
    total_deg[c] += degree[v];
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (community[e->destination] == c)
        internal[c] += e->weight;
  }
  double modularity = 0;
  for (unsigned c = 0; c <= max_comm; c++) {
    double expected = total_deg[c] / total_weight;
    modularity += internal[c] / total_weight - expected * expected;
  }
  return modularity;
}

double calculatePathWeight(const Graph *g, const unsigned *path, unsigned length) {
  if (!path) return 0;
  double weight = 0;
  for (unsigned i = 1; i < length; i++) weight += get_first_edge_weight(g, path[i - 1], path[i]);
  return weight;
}



[[nodiscard]] double *calculate_degree_centrality(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  double *centrality = calloc(g->size, sizeof(double));
  if (!centrality) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      centrality[v] += e->weight;
  return centrality;
}

[[nodiscard]] double *calculate_closeness_centrality(const Graph *g) {
  if (!g) return nullptr;
  double **distance = calculate_all_pairs_weighted_distances(g);
  double *centrality = calloc(g->size, sizeof(double));
  if (!distance || !centrality) {
    free_matrix(g->size, distance);
    free(centrality);
    return nullptr;
  }
  for (unsigned u = 0; u < g->size; u++) {
    double total = 0;
    unsigned count = 0;
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && distance[u][v] != INFINITY) {
        total += distance[u][v];
        count++;
      }
    if (total > 0)
      centrality[u] = (double) count * count / total / (g->size - 1);
    else
      centrality[u] = 0;
  }
  free_matrix(g->size, distance);
  return centrality;
}

[[nodiscard]] double *calculateBetweennessCentrality(const Graph *g) {
  if (!is_valid(g) || has_negative_weights(g)) return nullptr;
  unsigned n = g->size;
  double *c = calloc(n, sizeof(double));
  if (!c || !n) return c;
  double d[n][n], p[n][n];
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++) {
      d[u][v] = u == v ? 0 : INFINITY;
      p[u][v] = u == v;
    }
  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->weight < d[u][e->destination]) {
        d[u][e->destination] = e->weight;
        p[u][e->destination] = 1;
      }
  for (unsigned w = 0; w < n; w++)
    for (unsigned u = 0; u < n; u++)
      for (unsigned v = 0; v < n; v++) {
        double t = d[u][w] + d[w][v];
        if (t < d[u][v] - 1e-9) {
          d[u][v] = t;
          p[u][v] = p[u][w] * p[w][v];
        } else if (t == d[u][v] && w != u && w != v && d[u][v] < INFINITY) {
          p[u][v] += p[u][w] * p[w][v];
        }
      }
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++)
      if (u != v && p[u][v] > 0)
        for (unsigned w = 0; w < n; w++)
          if (w != u && w != v && fabs(d[u][w] + d[w][v] - d[u][v]) < 1e-9)
            c[w] += p[u][w] * p[w][v] / p[u][v];
  return c;
}

[[nodiscard]] double *calculate_harmonic_centrality(const Graph *g) {
  if (!g || g->size == 0) return nullptr;
  double **distance = calculate_all_pairs_weighted_distances(g);
  double *centrality = calloc(g->size, sizeof(double));
  if (!distance || !centrality) {
    free_matrix(g->size, distance);
    free(centrality);
    return nullptr;
  }
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v)
        centrality[u] += 1 / distance[u][v];
  free_matrix(g->size, distance);
  return centrality;
}

[[nodiscard]] double *calculate_subgraph_centrality(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  unsigned n = g->size;
  double M[n][n] = {};
  double scale = 1.0 / (1 << 20);
  for (unsigned u = 0; u < n; u++) {
    M[u][u] = 1;
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < n)
        M[u][e->destination] += scale;
  }
  for (unsigned step = 0; step < 20; step++) {
    double tmp[n][n] = {};
    for (unsigned i = 0; i < n; i++)
      for (unsigned k = 0; k < n; k++)
        if (M[i][k] != 0)
          for (unsigned j = 0; j < n; j++)
            tmp[i][j] += M[i][k] * M[k][j];
    for (unsigned i = 0; i < n; i++)
      for (unsigned j = 0; j < n; j++)
        M[i][j] = tmp[i][j];
  }
  double *sc = malloc(n * sizeof(double));
  if (!sc) return nullptr;
  for (unsigned u = 0; u < n; u++) sc[u] = M[u][u];
  return sc;
}

[[nodiscard]] double *calculateLoadCentrality(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double *centrality = calloc(g->size, sizeof(double));
  if (!centrality) return nullptr;
  for (unsigned s = 0; s < g->size; s++) {
    bool visited[g->size] = {};
    double distance[g->size];
    for (unsigned u = 0; u < g->size; u++) distance[u] = INFINITY;
    distance[s] = 0;
    double sigma[g->size] = {};
    sigma[s] = 1;
    unsigned stack[g->size], top = 0;
    while (true) {
      unsigned u = g->size;
      double minimum_distance = INFINITY;
      for (unsigned v = 0; v < g->size; v++)
        if (!visited[v] && distance[v] < minimum_distance) {
          minimum_distance = distance[v];
          u = v;
        }
      if (u == g->size) break;
      visited[u] = true;
      stack[top++] = u;
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination < g->size && e->weight > 0) {
          if (distance[u] + e->weight < distance[e->destination]) {
            distance[e->destination] = distance[u] + e->weight;
            sigma[e->destination] = sigma[u];
          } else if (distance[u] + e->weight == distance[e->destination]) {
            sigma[e->destination] += sigma[u];
          }
        }
    }
    double delta[g->size] = {};
    while (top > 0) {
      unsigned u = stack[--top];
      if (distance[u] < INFINITY)
        for (unsigned v = 0; v < g->size; v++)
          if (distance[v] < INFINITY)
            for (Edge *e = g->edges[v]; e; e = e->next)
              if (e->destination == u && e->weight > 0 && fabs((distance[v] + e->weight) - distance[u]) < 1e-9 && sigma[u] > 0)
                delta[v] += (sigma[v] / sigma[u]) * (1 + delta[u]);
      if (u != s) centrality[u] += delta[u];
    }
  }
  return centrality;
}

[[nodiscard]] double *calculate_information_centrality(const Graph *g) {
  if (!g || g->size < 2 || !g->edges) return nullptr;
  unsigned n = g->size;
  double matrix[n][n], inv[n][n];

  for (unsigned u = 0; u < n; u++) {
    for (unsigned v = 0; v < n; v++) matrix[u][v] = 1.0;
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u != e->destination && e->destination < n && e->weight > 0) {
        matrix[u][e->destination] -= 1.0 / e->weight;
        matrix[u][u] += 1.0 / e->weight;
      }
  }

  if (!invert_matrix(n, matrix, inv)) return nullptr;

  double trace = compute_matrix_trace(n, inv);

  double *centrality = calloc(n, sizeof(double));
  if (!centrality) return nullptr;

  for (unsigned u = 0; u < n; u++) {
    double row = 0.0;
    for (unsigned v = 0; v < n; v++) row += inv[u][v];
    double denominator = inv[u][u] * n + trace - 2.0 * row;
    if (denominator < 1e-9) {
      free(centrality);
      return nullptr;
    }
    centrality[u] = n / denominator;
  }

  return centrality;
}

[[nodiscard]] double *calculate_eigenvector_centrality(const Graph *graph) {
  if (!graph || graph->size == 0 || !graph->edges) return nullptr;
  double *vector = malloc(graph->size * sizeof(double));
  if (!vector) return nullptr;
  for (unsigned index = 0; index < graph->size; index++)
    vector[index] = 1;
  double tolerance = 1e-6;
  double error = 1;
  unsigned iteration = 0;
  while (error > tolerance && iteration++ < 1000) {
    double norm = 0;
    double temporary[graph->size] = {};
    for (unsigned source = 0; source < graph->size; source++)
      for (Edge *edge = graph->edges[source]; edge; edge = edge->next)
        if (edge->destination < graph->size && edge->weight > 0)
          temporary[edge->destination] += vector[source] * edge->weight;
    for (unsigned source = 0; source < graph->size; source++) {
      temporary[source] = (temporary[source] + vector[source]) / 2;
      norm += temporary[source] * temporary[source];
    }
    norm = sqrt(norm);
    error = 0;
    for (unsigned source = 0; source < graph->size; source++) {
      double next = temporary[source] / norm;
      double difference = fabs(next - vector[source]);
      if (difference > error) error = difference;
      vector[source] = next;
    }
  }
  return vector;
}

[[nodiscard]] double *calculate_random_walk_betweenness_centrality(const Graph *graph) {
  if (!graph || graph->size < 2 || !graph->edges) return nullptr;
  unsigned size = graph->size;
  double *result = calloc(size, sizeof(double));
  if (!result) return nullptr;
  double matrix[size][size + 1], voltage[size];
  for (unsigned source = 0; source < size; source++) {
    for (unsigned target = 0; target < size; target++) {
      if (source == target) continue;
      for (unsigned row = 0; row < size; row++) {
        for (unsigned column = 0; column <= size; column++) matrix[row][column] = 0.0;
        if (row == target) {
          matrix[row][row] = 1.0;
          continue;
        }
        for (Edge *edge = graph->edges[row]; edge; edge = edge->next)
          if (edge->destination < size) {
            matrix[row][row] += edge->weight;
            matrix[row][edge->destination] -= edge->weight;
          }
        if (row == source) matrix[row][size] = 1.0;
      }
      for (unsigned pivot = 0; pivot < size; pivot++) {
        if (fabs(matrix[pivot][pivot]) < 1e-12) {
          free(result);
          return nullptr;
        }
        for (unsigned row = pivot + 1; row < size; row++) {
          double factor = matrix[row][pivot] / matrix[pivot][pivot];
          for (unsigned column = pivot; column <= size; column++) matrix[row][column] -= factor * matrix[pivot][column];
        }
      }
      for (int row = size - 1; row >= 0; row--) {
        double sum = matrix[row][size];
        for (unsigned column = row + 1; column < size; column++) sum -= matrix[row][column] * voltage[column];
        voltage[row] = sum / matrix[row][row];
      }
      for (unsigned vertex = 0; vertex < size; vertex++) {
        if (vertex == source || vertex == target) {
          result[vertex] += 1.0;
          continue;
        }
        double current = 0.0;
        for (Edge *edge = graph->edges[vertex]; edge; edge = edge->next)
          if (edge->destination < size)
            current += edge->weight * fabs(voltage[vertex] - voltage[edge->destination]);
        result[vertex] += 0.5 * current;
      }
    }
  }
  for (unsigned vertex = 0; vertex < size; vertex++) result[vertex] /= size * (size - 1);
  return result;
}

[[nodiscard]] double *calculate_coreness_centrality(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double *coreness = malloc(g->size * sizeof(double));
  if (!coreness) return nullptr;
  bool removed[g->size] = {};
  double current_core_level = 0;
  for (unsigned step = 0; step < g->size; step++) {
    unsigned minimum_vertex = g->size;
    double minimum_degree = INFINITY;
    for (unsigned v = 0; v < g->size; v++) {
      if (removed[v]) continue;
      double current_degree = 0;
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination < g->size && !isnan(e->weight) && !removed[e->destination])
          current_degree += e->weight;
      if (minimum_vertex == g->size || current_degree < minimum_degree) {
        minimum_degree = current_degree;
        minimum_vertex = v;
      }
    }
    if (minimum_vertex == g->size) break;
    if (minimum_degree > current_core_level) current_core_level = minimum_degree;
    coreness[minimum_vertex] = current_core_level;
    removed[minimum_vertex] = true;
  }
  return coreness;
}

[[nodiscard]] double *calculate_pagerank_centrality(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  unsigned n = g->size;
  double *rank = malloc(n * sizeof(double));
  if (!rank) return nullptr;
  double buffer[2][n];
  double out_weight_sum[n] = {};
  for (unsigned v = 0; v < n; v++) {
    buffer[0][v] = 1.0 / n;
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < n && e->weight > 0.0)
        out_weight_sum[v] += e->weight;
  }
  const double d = 0.85;
  const int iterations = 100;
  for (int i = 0; i < iterations; i++) {
    int source = i % 2;
    int destination = 1 - source;
    for (unsigned u = 0; u < n; u++) buffer[destination][u] = (1.0 - d) / n;
    for (unsigned u = 0; u < n; u++) {
      if (out_weight_sum[u] > 0.0) {
        for (Edge *e = g->edges[u]; e; e = e->next) {
          if (e->destination < n && e->weight > 0.0)
            buffer[destination][e->destination] += d * buffer[source][u] * (e->weight / out_weight_sum[u]);
        }
      } else {
        for (unsigned v = 0; v < n; v++) buffer[destination][v] += d * buffer[source][u] / n;
      }
    }
  }
  for (unsigned v = 0; v < n; v++) rank[v] = buffer[iterations % 2][v];
  return rank;
}

[[nodiscard]] double *calculate_laplacian_spectrum(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g)) return nullptr;
  double *spectrum = malloc(g->size * sizeof(double));
  if (g->size == 0 || !spectrum) return spectrum;

  double L[g->size][g->size];
  fill_laplacian_matrix(g, g->size, L);
  jacobi_eigenvalues(g->size, L, spectrum);
  return spectrum;
}

double *calculate_normalized_laplacian_spectrum(const Graph *g) {
    if (!is_valid(g) || g->size == 0) return nullptr;

    unsigned n = g->size;
    double *spectrum = malloc(n * sizeof(double));
    if (!spectrum) return nullptr;

    double L_norm[n][n];
    fill_normalized_laplacian_matrix(g, n, L_norm);
    jacobi_eigenvalues(n, L_norm, spectrum);

    return spectrum;
}

[[nodiscard]] double *calculate_distance_laplacian_spectrum(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  double *spectrum = malloc(g->size * sizeof(double));
  if (g->size == 0 || !spectrum) return spectrum;
  double **D = calculate_all_pairs_weighted_distances(g);
  if (!D) {
    free(spectrum);
    return nullptr;
  }
  double LD[g->size][g->size] = {};
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && D[u][v] < INFINITY) {
        LD[u][u] += D[u][v];
        LD[u][v] = -D[u][v];
      }
  free_matrix(g->size, D);
  jacobi_eigenvalues(g->size, LD, spectrum);
  return spectrum;
}

double *calculate_signless_laplacian_spectrum(const Graph *g) {
    if (!is_valid(g) || g->size == 0) return nullptr;

    unsigned n = g->size;
    double *spectrum = malloc(n * sizeof(double));
    if (!spectrum) return nullptr;

    double Q[n][n];
    fill_signless_laplacian_matrix(g, n, Q);
    jacobi_eigenvalues(n, Q, spectrum);

    return spectrum;
}

[[nodiscard]] double *find_minimum_fractional_vertex_cover_by_backtracking(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  double *best = calloc(g->size, sizeof(double));
  if (!best) return nullptr;
  if (g->size == 0) return best;
  unsigned digits[g->size] = {};
  double cur[g->size], best_sum = INFINITY, vals[3] = {0.0, 0.5, 1.0};
  while (true) {
    double sum = 0;
    for (unsigned i = 0; i < g->size; i++) {
      cur[i] = vals[digits[i]];
      sum += cur[i];
    }
    if (sum < best_sum && is_fractional_vertex_cover(g, cur)) {
      best_sum = sum;
      for (unsigned i = 0; i < g->size; i++) best[i] = cur[i];
    }
    unsigned pos = 0;
    while (pos < g->size && ++digits[pos] == 3) digits[pos++] = 0;
    if (pos == g->size) break;
  }
  return best;
}

[[nodiscard]] double *find_minimum_fractional_vertex_cover_by_bipartite_matching(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double *result = calloc(g->size, sizeof(double));
  if (!result) return nullptr;
  unsigned total = g->size * 2 + 2, source = total - 2, sink = total - 1;
  int capacity[total][total] = {}, flow[total][total] = {};
  unsigned parent[total], queue[total];
  for (unsigned v = 0; v < g->size; v++) {
    capacity[source][v] = 1;
    capacity[v + g->size][sink] = 1;
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        capacity[v][e->destination + g->size] = total;
  }
  while (true) {
    for (unsigned index = 0; index < total; index++) parent[index] = total;
    unsigned head = 0, tail = 0;
    queue[tail++] = source;
    parent[source] = source;
    while (head < tail) {
      unsigned current = queue[head++];
      for (unsigned neighbor = 0; neighbor < total; neighbor++)
        if (parent[neighbor] == total && capacity[current][neighbor] > flow[current][neighbor]) {
          parent[neighbor] = current;
          queue[tail++] = neighbor;
        }
    }
    if (parent[sink] == total) break;
    unsigned increment = total;
    for (unsigned vertex = sink; vertex != source; vertex = parent[vertex]) {
      unsigned residual = capacity[parent[vertex]][vertex] - flow[parent[vertex]][vertex];
      if (residual < increment) increment = residual;
    }
    for (unsigned vertex = sink; vertex != source; vertex = parent[vertex]) {
      flow[parent[vertex]][vertex] += increment;
      flow[vertex][parent[vertex]] -= increment;
    }
  }
  for (unsigned vertex = 0; vertex < g->size; vertex++) {
    double left = parent[vertex] == total ? 0.5 : 0.0;
    double right = parent[vertex + g->size] != total ? 0.5 : 0.0;
    result[vertex] = left + right;
  }
  return result;
}

[[nodiscard]] double *calculate_chromatic_polynomial(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g)) return nullptr;
  unsigned n = g->size;

  double *coeffs = calloc(n + 1, sizeof(double));
  if (!coeffs) return nullptr;

  // Self-loop makes proper vertex coloring impossible for all lambda: P(G, lambda) = 0
  if (has_self_loops(g)) return coeffs;

  // Find the first undirected edge {u, v} (with u < v)
  unsigned u = n, v = n;
  for (unsigned i = 0; i < n && u == n; i++)
    for (Edge *e = g->edges[i]; e; e = e->next)
      if (i < e->destination) {
        u = i;
        v = e->destination;
        break;
      }

  // Base case: Empty graph E_n has chromatic polynomial P(E_n, lambda) = lambda^n
  if (u == n) {
    coeffs[n] = 1.0;
    return coeffs;
  }

  // Deletion-contraction recurrence: P(G, lambda) = P(G - e, lambda) - P(G / e, lambda)
  Graph *deleted = copy_graph(g);
  if (!deleted) {
    free(coeffs);
    return nullptr;
  }
  while (has_directed_edge(deleted, u, v))
    delete_first_undirected_edge(deleted, u, v);

  Graph *contracted = copy_graph(g);
  if (!contracted) {
    delete_graph(deleted);
    free(coeffs);
    return nullptr;
  }
  contract_vertices(contracted, u, v);

  double *p_del = calculate_chromatic_polynomial(deleted);
  double *p_con = calculate_chromatic_polynomial(contracted);
  delete_graph(deleted);
  delete_graph(contracted);

  if (!p_del || !p_con) {
    free(p_del);
    free(p_con);
    free(coeffs);
    return nullptr;
  }

  // deleted has n vertices (indices 0..n), contracted has n - 1 vertices (indices 0..n-1)
  for (unsigned k = 0; k <= n; k++) coeffs[k] = p_del[k];
  for (unsigned k = 0; k < n; k++) coeffs[k] -= p_con[k];

  free(p_del);
  free(p_con);
  return coeffs;
}

[[nodiscard]] double *calculate_characteristic_polynomial(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  unsigned n = g->size;

  double *coeffs = calloc(n + 1, sizeof(double));
  if (!coeffs) return nullptr;
  coeffs[n] = 1.0;
  if (n == 0) return coeffs;

  double a[n][n];
  fill_weighted_adjacency_matrix(g, n, a);

  double b[n][n] = {};
  double ab[n][n] = {};

  for (unsigned k = 1; k <= n; k++) {
    for (unsigned i = 0; i < n; i++)
      for (unsigned j = 0; j < n; j++)
        b[i][j] = ab[i][j] + (i == j ? coeffs[n - k + 1] : 0.0);

    multiply_matrices(n, a, b, ab);
    coeffs[n - k] = -compute_matrix_trace(n, ab) / (double)k;
  }

  return coeffs;
}

[[nodiscard]] double *calculate_independence_polynomial(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  unsigned n = g->size;
  double *coeffs = calloc(n + 1, sizeof(double));
  if (!coeffs) return nullptr;

  bool subset[n ? n : 1] = {};
  do {
    if (isIndependentSet(g, subset)) {
      unsigned k = count_subset_elements(n, subset);
      coeffs[k] += 1;
    }
  } while (n > 0 && next_subset(n, subset));

  return coeffs;
}

[[nodiscard]] double *calculate_clique_polynomial(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  unsigned n = g->size;
  double *coeffs = calloc(n + 1, sizeof(double));
  if (!coeffs) return nullptr;

  bool subset[n ? n : 1] = {};
  do {
    if (is_clique(g, subset)) {
      unsigned k = count_subset_elements(n, subset);
      coeffs[k] += 1;
    }
  } while (n > 0 && next_subset(n, subset));

  return coeffs;
}

static void count_matchings_rec(const Graph *g, unsigned u, Edge *e, bool used[g->size], unsigned k, double *coeffs) {
  if (!e) {
    if (u + 1 >= g->size) {
      double sign = (k % 2 == 0) ? 1.0 : -1.0;
      coeffs[g->size - 2 * k] += sign;
      return;
    }
    count_matchings_rec(g, u + 1, g->edges[u + 1], used, k, coeffs);
    return;
  }

  // Branch 1: Exclude edge e
  count_matchings_rec(g, u, e->next, used, k, coeffs);

  // Branch 2: Include edge e if u < destination and neither endpoint is matched yet
  unsigned v = e->destination;
  if (u < v && v < g->size && !used[u] && !used[v]) {
    used[u] = used[v] = true;
    count_matchings_rec(g, u, e->next, used, k + 1, coeffs);
    used[u] = used[v] = false;
  }
}

[[nodiscard]] double *calculate_matching_polynomial(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g)) return nullptr;
  unsigned n = g->size;

  double *coeffs = calloc(n + 1, sizeof(double));
  if (!coeffs) return nullptr;

  if (n == 0) {
    coeffs[0] = 1.0;
    return coeffs;
  }

  bool used[n] = {};
  count_matchings_rec(g, 0, g->edges[0], used, 0, coeffs);
  return coeffs;
}

static double binomial_coefficient(unsigned n, unsigned k) {
  if (k > n) return 0.0;
  if (k > n - k) k = n - k;
  double result = 1.0;
  for (unsigned i = 1; i <= k; i++)
    result = result * (double)(n - k + i) / (double)i;
  return result;
}

[[nodiscard]] double *calculate_reliability_polynomial(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g)) return nullptr;

  unsigned n = g->size;
  unsigned m = count_undirected_edges(g);

  double *coeffs = calloc(m + 1, sizeof(double));
  if (!coeffs) return nullptr;

  if (n <= 1) {
    coeffs[0] = 1.0;
    return coeffs;
  }

  if (m < n - 1 || !is_weakly_connected(g)) return coeffs;

  // Collect all undirected edges (eu[i], ev[i])
  unsigned eu[m], ev[m], idx = 0;
  for (unsigned u = 0; u < n; u++) {
    bool skip_loop = false;
    for (Edge *e = g->edges[u]; e; e = e->next) {
      unsigned v = e->destination;
      if (u > v) continue;
      if (u == v && (skip_loop = !skip_loop)) continue;
      eu[idx] = u;
      ev[idx] = v;
      idx++;
    }
  }

  // Count connected spanning subgraphs N[k] for each edge count k = n - 1 .. m
  double N[m + 1] = {};
  bool subset[m] = {};
  while (next_subset(m, subset)) {
    unsigned k = count_subset_elements(m, subset);
    if (k < n - 1) continue;

    Graph *sub = create_graph(n);
    if (!sub) {
      free(coeffs);
      return nullptr;
    }
    for (unsigned i = 0; i < m; i++)
      if (subset[i])
        add_undirected_edge(sub, eu[i], ev[i]);

    if (is_weakly_connected(sub))
      N[k] += 1.0;

    delete_graph(sub);
  }

  // Expand sum_{k=0}^m N[k] * p^k * (1 - p)^(m - k) into power basis sum_{j=0}^m coeffs[j] * p^j
  for (unsigned k = n - 1; k <= m; k++) {
    if (N[k] == 0.0) continue;
    for (unsigned i = 0; i <= m - k; i++) {
      double sign = (i % 2 == 0) ? 1.0 : -1.0;
      coeffs[k + i] += N[k] * sign * binomial_coefficient(m - k, i);
    }
  }

  return coeffs;
}

[[nodiscard]] double *calculate_eccentricity_centrality(const Graph *g) {
    if (g->size == 0) return nullptr;

    unsigned n = g->size;
    double *centrality = malloc(n * sizeof(double));
    unsigned **dist = calculate_all_pairs_unweighted_distances(g);

    for (unsigned v = 0; v < n; v++) {
        unsigned max_dist = 0;
        for (unsigned u = 0; u < n; u++) {
            if (dist[v][u] > max_dist) {
                max_dist = dist[v][u];
            }
        }

        if (max_dist == 0 || max_dist == UINT_MAX) {
            centrality[v] = 0.0;
        } else {
            centrality[v] = 1.0 / (double)max_dist;
        }
    }

    free_unsigned_matrix(n, dist);
    return centrality;
}

double *calculate_radiality_centrality(const Graph *g) {
    if (g->size == 0) return nullptr;

    unsigned n = g->size;
    double *centrality = malloc(n * sizeof(double));
    if (n == 1) {
        centrality[0] = 0.0;
        return centrality;
    }

    unsigned **dist = calculate_all_pairs_unweighted_distances(g);

    unsigned diameter = 0;
    for (unsigned u = 0; u < n; u++) {
        for (unsigned v = 0; v < n; v++) {
            if (dist[u][v] != UINT_MAX && dist[u][v] > diameter) {
                diameter = dist[u][v];
            }
        }
    }

    for (unsigned v = 0; v < n; v++) {
        double sum = 0.0;
        for (unsigned u = 0; u < n; u++) {
            if (u != v && dist[v][u] != UINT_MAX) {
                sum += (double)(diameter + 1 - dist[v][u]);
            }
        }
        centrality[v] = sum / (double)(n - 1);
    }

    free_unsigned_matrix(n, dist);
    return centrality;
}

[[nodiscard]] double *calculateBellmanFord(const Graph *g, unsigned v) {
  if (!g || !g->edges || v >= g->size) return nullptr;
  double *distance = malloc(g->size * sizeof(double));
  if (!distance) return nullptr;
  for (unsigned u = 0; u < g->size; u++) distance[u] = INFINITY;
  distance[v] = 0;
  for (unsigned i = 1; i < g->size; i++)
    for (unsigned u = 0; u < g->size; u++)
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination < g->size && distance[u] + e->weight < distance[e->destination])
          distance[e->destination] = distance[u] + e->weight;
  for (unsigned i = 1; i < g->size; i++)
    for (unsigned u = 0; u < g->size; u++)
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination < g->size && distance[u] + e->weight < distance[e->destination])
          distance[e->destination] = -INFINITY;
  return distance;
}

[[nodiscard]] double *calculate_weighted_distances(const Graph *g, unsigned start) {
  if (!is_valid(g) || start >= g->size) return nullptr;
  double *distances = malloc(g->size * sizeof(double));
  if (!distances) return nullptr;
  bool visited[g->size] = {};
  for (unsigned v = 0; v < g->size; v++) distances[v] = INFINITY;
  distances[start] = 0;
  while (true) {
    unsigned u = UINT_MAX;
    double best = INFINITY;
    for (unsigned v = 0; v < g->size; v++)
      if (!visited[v] && distances[v] < best) {
        best = distances[v];
        u = v;
      }
    if (u == UINT_MAX) break;
    visited[u] = true;
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (!visited[e->destination] && distances[u] + e->weight < distances[e->destination])
        distances[e->destination] = distances[u] + e->weight;
  }
  return distances;
}



[[nodiscard]] double (*calculate_graph_layout(const Graph *g, unsigned iterations))[2] {
  if (!is_valid(g) || g->size == 0) return nullptr;
  double (*pos)[2] = malloc(g->size * sizeof(*pos));
  if (!pos) return nullptr;
  for (unsigned v = 0; v < g->size; v++) {
    double angle = 2 * M_PI * v / g->size;
    pos[v][0] = cos(angle);
    pos[v][1] = sin(angle);
  }
  double disp[g->size][2];
  double k = sqrt(4.0 / g->size);
  double temp = 1.0;
  for (unsigned iter = 0; iter < iterations; iter++) {
    for (unsigned v = 0; v < g->size; v++) disp[v][0] = disp[v][1] = 0;
    for (unsigned u = 0; u < g->size; u++)
      for (unsigned v = u + 1; v < g->size; v++) {
        double dx = pos[u][0] - pos[v][0], dy = pos[u][1] - pos[v][1];
        double dist = hypot(dx, dy);
        if (dist > 0.0) {
          double force = (k * k) / dist;
          double fx = (dx / dist) * force, fy = (dy / dist) * force;
          disp[u][0] += fx;
          disp[u][1] += fy;
          disp[v][0] -= fx;
          disp[v][1] -= fy;
        }
      }
    for (unsigned u = 0; u < g->size; u++)
      for (Edge *e = g->edges[u]; e; e = e->next) {
        unsigned v = e->destination;
        if (u == v) continue;
        double dx = pos[u][0] - pos[v][0], dy = pos[u][1] - pos[v][1];
        double dist = hypot(dx, dy);
        if (dist > 0) {
          double force = (dist * dist) / k;
          double fx = (dx / dist) * force, fy = (dy / dist) * force;
          disp[u][0] -= fx;
          disp[u][1] -= fy;
          disp[v][0] += fx;
          disp[v][1] += fy;
        }
      }
    for (unsigned v = 0; v < g->size; v++) {
      double dist = hypot(disp[v][0], disp[v][1]);
      if (dist > 0) {
        double step = fmin(dist, temp);
        pos[v][0] += (disp[v][0] / dist) * step;
        pos[v][1] += (disp[v][1] / dist) * step;
      }
    }
    temp *= 0.95;
  }
  return pos;
}



[[nodiscard]] double **calculate_all_pairs_weighted_distances(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double **distances = malloc(g->size * sizeof(double *));
  if (!distances) return nullptr;
  for (unsigned v = 0; v < g->size; v++) {
    distances[v] = calculateBellmanFord(g, v);
    if (!distances[v]) {
      free_matrix(v, distances);
      return nullptr;
    }
  }
  return distances;
}

[[nodiscard]] double **calculate_all_pairs_weighted_distances_by_floyd_warshall(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return nullptr;
  unsigned n = g->size;
  double **dist = allocate_zero_matrix(n, n);
  if (!dist) return nullptr;

  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++)
      dist[u][v] = (u == v) ? 0.0 : INFINITY;

  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < n && e->weight < dist[u][e->destination])
        dist[u][e->destination] = e->weight;

  for (unsigned w = 0; w < n; w++)
    for (unsigned u = 0; u < n; u++)
      for (unsigned v = 0; v < n; v++)
        if (isfinite(dist[u][w]) && isfinite(dist[w][v]) && dist[u][w] + dist[w][v] < dist[u][v])
          dist[u][v] = dist[u][w] + dist[w][v];

  for (unsigned v = 0; v < n; v++)
    if (dist[v][v] < 0) {
      free_matrix(n, dist);
      return nullptr;
    }

  return dist;
}

[[nodiscard]] double **calculate_all_pairs_weighted_distances_by_johnson(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return nullptr;
  unsigned n = g->size;

  // Step 1: Run Bellman-Ford from a virtual source connected to all vertices with weight 0.
  double h[n] = {};
  for (unsigned i = 0; i < n; i++)
    for (unsigned u = 0; u < n; u++)
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination < n && h[u] + e->weight < h[e->destination])
          h[e->destination] = h[u] + e->weight;

  // Check for negative-weight cycles
  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < n && h[u] + e->weight < h[e->destination])
        return nullptr;

  double **distances = allocate_zero_matrix(n, n);
  if (!distances) return nullptr;

  // Step 2: Run Dijkstra from every vertex using reweighted edges w'(u, v) = w(u, v) + h[u] - h[v]
  for (unsigned s = 0; s < n; s++) {
    bool visited[n] = {};
    for (unsigned v = 0; v < n; v++) distances[s][v] = INFINITY;
    distances[s][s] = 0;

    while (true) {
      unsigned u = n;
      double minimum = INFINITY;
      for (unsigned v = 0; v < n; v++)
        if (!visited[v] && distances[s][v] < minimum) {
          minimum = distances[s][v];
          u = v;
        }
      if (u == n) break;
      visited[u] = true;

      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination < n) {
          double reweighted = e->weight + h[u] - h[e->destination];
          if (!visited[e->destination] && distances[s][u] + reweighted < distances[s][e->destination])
            distances[s][e->destination] = distances[s][u] + reweighted;
        }
    }

    // Step 3: Restore original path weights d(s, v) = d'(s, v) - h[s] + h[v]
    for (unsigned v = 0; v < n; v++)
      if (isfinite(distances[s][v]))
        distances[s][v] += h[v] - h[s];
  }

  return distances;
}

[[nodiscard]] double **calculate_jaccard_coefficient_matrix(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double **matrix = allocate_zero_matrix(g->size, g->size);
  if (!matrix) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++) {
      unsigned intersection_count = 0, union_count = 0;
      for (unsigned w = 0; w < g->size; w++) {
        bool has_u = has_directed_edge(g, u, w);
        bool has_v = has_directed_edge(g, v, w);
        if (has_u && has_v) intersection_count++;
        if (has_u || has_v) union_count++;
      }
      matrix[u][v] = union_count == 0 ? 1 : (double)intersection_count / union_count;
    }
  return matrix;
}

[[nodiscard]] double **calculate_adamic_adar_index(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double **scores = allocate_zero_matrix(g->size, g->size);
  if (!scores) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v)
        for (unsigned w = 0; w < g->size; w++)
          if (has_directed_edge(g, u, w) && has_directed_edge(g, v, w) && get_out_degree(g, w) > 1)
            scores[u][v] += 1 / log(get_out_degree(g, w));
  return scores;
}

[[nodiscard]] double **calculate_preferential_attachment(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double **matrix = allocate_zero_matrix(g->size, g->size);
  if (!matrix) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      matrix[u][v] = (double)get_out_degree(g, u) * get_out_degree(g, v);
  return matrix;
}

[[nodiscard]] double **calculate_ollivier_ricci_curvature(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double **curvature = allocate_zero_matrix(g->size, g->size);
  double **distances = calculate_all_pairs_weighted_distances(g);
  if (!curvature || !distances) {
    free_matrix(g->size, curvature);
    free_matrix(g->size, distances);
    return nullptr;
  }
  double mu[g->size][g->size] = {};
  for (unsigned u = 0; u < g->size; u++) {
    unsigned degree = get_out_degree(g, u);
    if (degree > 0) {
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination < g->size)
          mu[u][e->destination] = 1.0 / degree;
    } else {
      mu[u][u] = 1;
    }
  }
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && distances[u][e->destination] > 0 && !isinf(distances[u][e->destination])) {
        double cost = 0, supply[g->size], demand[g->size];
        for (unsigned i = 0; i < g->size; i++) {
          supply[i] = mu[u][i];
          demand[i] = mu[e->destination][i];
        }
        for (unsigned i = 0; i < g->size; i++)
          for (unsigned j = 0; j < g->size && supply[i] > 0; j++)
            if (demand[j] > 0) {
              double gain = supply[i] < demand[j] ? supply[i] : demand[j];
              cost += gain * distances[i][j];
              supply[i] -= gain;
              demand[j] -= gain;
            }
        curvature[u][e->destination] = 1 - cost / distances[u][e->destination];
      }
  free_matrix(g->size, distances);
  return curvature;
}

[[nodiscard]] double **calculate_forman_ricci_curvature(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  double **curvature = allocate_zero_matrix(g->size, g->size);
  if (!curvature) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e1 = g->edges[v]; e1; e1 = e1->next)
      if (e1->destination < g->size && e1->weight > 0) {
        curvature[v][e1->destination] = 2;
        for (Edge *e2 = g->edges[v]; e2; e2 = e2->next)
          if (e2->destination < g->size && e2->weight > 0 && e2->destination != e1->destination)
            curvature[v][e1->destination] -= sqrt(e2->weight / e1->weight);
        for (Edge *e2 = g->edges[e1->destination]; e2; e2 = e2->next)
          if (e2->destination < g->size && e2->weight > 0 && e2->destination != v)
            curvature[v][e1->destination] -= sqrt(e2->weight / e1->weight);
      }
  return curvature;
}

[[nodiscard]] double **calculate_resource_allocation_index(const Graph *g) {
  if (!g) return nullptr;
  double **matrix = allocate_zero_matrix(g->size, g->size);
  if (!matrix) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && !has_directed_edge(g, u, v))
        for (unsigned w = 0; w < g->size; w++)
          if (has_directed_edge(g, u, w) && has_directed_edge(g, w, v) && get_out_degree(g, w) > 0)
            matrix[u][v] += 1 / (double)get_out_degree(g, w);
  return matrix;
}

[[nodiscard]] double **create_directed_normalized_laplacian_matrix(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  double **laplacian = allocate_zero_matrix(g->size, g->size);
  if (!laplacian) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    if (sum_out_weights(g, v) > 0)
      laplacian[v][v] = 1;
  for (unsigned v = 0; v < g->size; v++)
    if (sum_out_weights(g, v) > 0)
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination < g->size)
          laplacian[v][e->destination] -= e->weight / sum_out_weights(g, v);
  return laplacian;
}

[[nodiscard]] double **create_undirected_normalized_laplacian_matrix(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  double **laplacian = allocate_zero_matrix(g->size, g->size);
  if (!laplacian) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    if (sum_out_weights(g, v) > 0)
      laplacian[v][v] = 1;
  for (unsigned v = 0; v < g->size; v++)
    if (sum_out_weights(g, v) > 0)
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination < g->size && sum_out_weights(g, e->destination) > 0)
          laplacian[v][e->destination] -= e->weight / sqrt(sum_out_weights(g, v) * sum_out_weights(g, e->destination));
  return laplacian;
}

[[nodiscard]] double **create_seidel_adjacency_matrix(const Graph *g) {
  if (!g || !g->edges) return nullptr;
  double **matrix = allocate_zero_matrix(g->size, g->size);
  if (!matrix) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      matrix[u][v] = u == v ? 0 : -1;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (u != e->destination && e->destination < g->size)
        matrix[u][e->destination] = 1;
  return matrix;
}

[[nodiscard]] double **calculate_cosine_similarity_matrix(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  double **sim = allocate_zero_matrix(g->size, g->size);
  if (!sim) return nullptr;
  double profiles[g->size][g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (e->destination < g->size)
        profiles[v][e->destination] += e->weight;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++) {
      double dot = 0;
      double norm_u = 0;
      double norm_v = 0;
      for (unsigned w = 0; w < g->size; w++) {
        dot += profiles[u][w] * profiles[v][w];
        norm_u += profiles[u][w] * profiles[u][w];
        norm_v += profiles[v][w] * profiles[v][w];
      }
      double denom = sqrt(norm_u) * sqrt(norm_v);
      sim[u][v] = denom == 0 ? 0 : dot / denom;
    }
  return sim;
}

[[nodiscard]] double **calculate_lewis_weights(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  unsigned n = g->size;
  double **w = allocate_zero_matrix(n, n);
  if (!w) return nullptr;
  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < n)
        w[u][e->destination] = 1;
  for (unsigned i = 0; i < 100; i++) {
    Graph *current = create_graph(n);
    for (unsigned u = 0; u < n; u++)
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (u < e->destination && e->destination < n && e->weight > 0)
          add_weighted_undirected_edge(current, u, e->destination, e->weight * e->weight / w[u][e->destination]);
    double r_tot = calculate_effective_graph_resistance(current);
    for (unsigned u = 0; u < n; u++)
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (u < e->destination && e->destination < n && e->weight > 0) {
          Graph *merged = copy_graph(current);
          contract_vertices(merged, u, e->destination);
          double r_eff = fmax(0, (r_tot - calculate_effective_graph_resistance(merged)) / n);
          delete_graph(merged);
          w[u][e->destination] = w[e->destination][u] = e->weight * sqrt(r_eff);
        }
    delete_graph(current);
  }
  return w;
}

[[nodiscard]] double **calculate_tutte_polynomial(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g)) return nullptr;
  unsigned n = g->size;
  unsigned m = count_undirected_edges(g);

  double **t = allocate_zero_matrix(n + 1, m + 1);
  if (!t) return nullptr;

  // Base case: No edges remain -> T_G(x, y) = 1
  if (m == 0) {
    t[0][0] = 1;
    return t;
  }

  // Case 1: Find any self-loop e = {u, u}; T_G(x, y) = y * T_{G - e}(x, y)
  for (unsigned u = 0; u < n; u++)
    if (has_directed_edge(g, u, u)) {
      Graph *deleted = copy_graph(g);
      if (!deleted) {
        free_matrix(n + 1, t);
        return nullptr;
      }
      delete_first_undirected_edge(deleted, u, u);

      double **sub = calculate_tutte_polynomial(deleted);
      delete_graph(deleted);
      if (!sub) {
        free_matrix(n + 1, t);
        return nullptr;
      }

      for (unsigned i = 0; i <= n; i++)
        for (unsigned j = 0; j < m; j++)
          t[i][j + 1] = sub[i][j];

      free_matrix(n + 1, sub);
      return t;
    }

  // Find the first non-loop edge e = {u, v} (with u < v)
  unsigned u = n, v = n;
  for (unsigned i = 0; i < n && u == n; i++)
    for (Edge *e = g->edges[i]; e; e = e->next)
      if (i < e->destination) {
        u = i;
        v = e->destination;
        break;
      }

  // Case 2: Bridge (isthmus); T_G(x, y) = x * T_{G / e}(x, y)
  if (is_undirected_bridge(g, u, v)) {
    Graph *contracted = copy_graph(g);
    if (!contracted) {
      free_matrix(n + 1, t);
      return nullptr;
    }
    contract_vertices(contracted, u, v);

    double **sub = calculate_tutte_polynomial(contracted);
    delete_graph(contracted);
    if (!sub) {
      free_matrix(n + 1, t);
      return nullptr;
    }

    for (unsigned i = 0; i < n; i++)
      for (unsigned j = 0; j < m; j++)
        t[i + 1][j] = sub[i][j];

    free_matrix(n, sub);
    return t;
  }

  // Case 3: Ordinary edge (neither bridge nor loop); T_G(x, y) = T_{G - e}(x, y) + T_{G / e}(x, y)
  Graph *deleted = copy_graph(g);
  Graph *contracted = copy_graph(g);
  if (!deleted || !contracted) {
    delete_graph(deleted);
    delete_graph(contracted);
    free_matrix(n + 1, t);
    return nullptr;
  }
  delete_first_undirected_edge(deleted, u, v);
  contract_vertices(contracted, u, v);

  double **t_del = calculate_tutte_polynomial(deleted);
  double **t_con = calculate_tutte_polynomial(contracted);
  delete_graph(deleted);
  delete_graph(contracted);

  if (!t_del || !t_con) {
    if (t_del) free_matrix(n + 1, t_del);
    if (t_con) free_matrix(n, t_con);
    free_matrix(n + 1, t);
    return nullptr;
  }

  for (unsigned i = 0; i <= n; i++)
    for (unsigned j = 0; j < m; j++)
      t[i][j] += t_del[i][j];

  for (unsigned i = 0; i < n; i++)
    for (unsigned j = 0; j < m; j++)
      t[i][j] += t_con[i][j];

  free_matrix(n + 1, t_del);
  free_matrix(n, t_con);
  return t;
}



[[nodiscard]] double complex *calculate_adjacency_spectrum(const Graph *g) {
  if (!is_valid(g) || g->size == 0) return nullptr;
  unsigned n = g->size;
  double complex *spectrum = malloc(n * sizeof(double complex));
  if (!spectrum) return nullptr;

  double A[n][n];
  fill_weighted_adjacency_matrix(g, n, A);

  double complex A_c[n][n];
  for (unsigned i = 0; i < n; i++)
    for (unsigned j = 0; j < n; j++)
      A_c[i][j] = A[i][j];

  qr_eigenvalues(n, A_c, spectrum);
  return spectrum;
}

[[nodiscard]] double complex *calculate_ihara_zeta_function_poles(const Graph *g, unsigned *num_poles) {
  if (num_poles) *num_poles = 0;
  if (!g || g->size == 0 || !g->edges || !num_poles) return nullptr;
  unsigned num_arcs = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && u < e->destination)
        num_arcs += 2;
  if (num_arcs == 0) return nullptr;
  unsigned src[num_arcs], dst[num_arcs], k = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && u < e->destination) {
        src[k] = u;
        dst[k++] = e->destination;
        src[k] = e->destination;
        dst[k++] = u;
      }
  double complex W[num_arcs][num_arcs] = {}, evals[num_arcs];
  for (unsigned i = 0; i < num_arcs; i++)
    for (unsigned j = 0; j < num_arcs; j++)
      if (dst[i] == src[j] && src[i] != dst[j])
        W[i][j] = 1;
  qr_eigenvalues(num_arcs, W, evals);
  double complex *poles = malloc(num_arcs * sizeof(double complex));
  if (!poles) return nullptr;
  for (unsigned i = 0; i < num_arcs; i++)
    if (cabs(evals[i]) > 1e-12)
      poles[(*num_poles)++] = 1 / evals[i];
  if (*num_poles == 0) {
    free(poles);
    return nullptr;
  }
  return poles;
}



[[nodiscard]] Graph *create_claw_graph(void) {
  Graph *g = create_graph(4);
  if (!g) return NULL;

  add_undirected_edge(g, 0, 1);
  add_undirected_edge(g, 0, 2);
  add_undirected_edge(g, 0, 3);

  return g;
}

[[nodiscard]] Graph *create_diamond_graph(void) {
  Graph *g = create_graph(4);
  if (!g) return NULL;

  add_undirected_edge(g, 0, 1);
  add_undirected_edge(g, 0, 2);
  add_undirected_edge(g, 1, 2);
  add_undirected_edge(g, 1, 3);
  add_undirected_edge(g, 2, 3);

  return g;
}

[[nodiscard]] Graph *create_bull_graph(void) {
  Graph *g = create_graph(5);
  if (!g) return NULL;

  add_undirected_edge(g, 0, 1);
  add_undirected_edge(g, 1, 2);
  add_undirected_edge(g, 0, 2);
  add_undirected_edge(g, 0, 3);
  add_undirected_edge(g, 1, 4);

  return g;
}

[[nodiscard]] Graph *create_house_graph(void) {
  Graph *g = create_graph(5);
  if (!g) return NULL;

  add_undirected_edge(g, 0, 1);
  add_undirected_edge(g, 1, 2);
  add_undirected_edge(g, 2, 3);
  add_undirected_edge(g, 3, 0);
  add_undirected_edge(g, 2, 4);
  add_undirected_edge(g, 3, 4);

  return g;
}

[[nodiscard]] Graph *create_gem_graph(void) {
  Graph *g = create_graph(5);
  if (!g) return NULL;

  add_undirected_edge(g, 0, 1);
  add_undirected_edge(g, 1, 2);
  add_undirected_edge(g, 2, 3);

  add_undirected_edge(g, 4, 0);
  add_undirected_edge(g, 4, 1);
  add_undirected_edge(g, 4, 2);
  add_undirected_edge(g, 4, 3);

  return g;
}

[[nodiscard]] Graph *create_petersen_graph(void) {
  Graph *g = create_graph(10);
  if (!g) return nullptr;

  for (unsigned i = 0; i < 5; i++) {
    add_undirected_edge(g, i, (i + 1) % 5);           // Outer 5-cycle: 0-1-2-3-4-0
    add_undirected_edge(g, i, i + 5);                 // Spokes: 0-5, 1-6, 2-7, 3-8, 4-9
    add_undirected_edge(g, i + 5, ((i + 2) % 5) + 5); // Inner pentagram: 5-7-9-6-8-5
  }

  return g;
}

[[nodiscard]] Graph *create_icosahedral_graph(void) {
  Graph *g = create_graph(12);
  if (!g) return nullptr;

  for (unsigned i = 0; i < 5; i++) {
    unsigned top = 1 + i;
    unsigned top_next = 1 + (i + 1) % 5;
    unsigned bot = 6 + i;
    unsigned bot_next = 6 + (i + 1) % 5;

    add_undirected_edge(g, 0, top);            // Top pole (0) to upper pentagon
    add_undirected_edge(g, top, top_next);     // Upper pentagon: 1-2-3-4-5-1
    add_undirected_edge(g, top, bot);          // Antiprism zigzag (vertical)
    add_undirected_edge(g, top, bot_next);     // Antiprism zigzag (diagonal)
    add_undirected_edge(g, bot, bot_next);     // Lower pentagon: 6-7-8-9-10-6
    add_undirected_edge(g, bot, 11);           // Lower pentagon to bottom pole (11)
  }

  return g;
}

[[nodiscard]] Graph *create_dodecahedral_graph(void) {
  Graph *g = create_graph(20);
  if (!g) return nullptr;

  for (unsigned i = 0; i < 5; i++) {
    add_undirected_edge(g, i, (i + 1) % 5);               // Outer 5-cycle: 0-1-2-3-4-0
    add_undirected_edge(g, i, 5 + 2 * i);                 // Spokes from outer to middle ring
    add_undirected_edge(g, 5 + i, 5 + (i + 1) % 5);       // Middle 10-cycle (first half)
    add_undirected_edge(g, 10 + i, 10 + (i + 1) % 5);     // Middle 10-cycle (second half)
    add_undirected_edge(g, 5 + 2 * i + 1, 15 + i);        // Spokes from middle to inner ring
    add_undirected_edge(g, 15 + i, 15 + (i + 1) % 5);     // Inner 5-cycle: 15-16-17-18-19-15
  }

  return g;
}

[[nodiscard]] Graph *string_to_graph(const char *string) {
  if (!string) return nullptr;
  const char *cursor1 = string;
  int consumed = 0;
  if (sscanf(cursor1, "{%n", &consumed) != 0 || consumed == 0) return nullptr;
  cursor1 += consumed;
  if (sscanf(cursor1, "}%n", &consumed) == 0 && consumed > 0) {
    cursor1 += consumed;
    if (*cursor1 != '\0') return nullptr;
    return create_graph(0);
  }
  unsigned max_vertex = 0;
  unsigned total_edges = 0;
  const char *cursor2 = cursor1;
  while (true) {
    unsigned u, v;
    double w;
    consumed = 0;
    const char *format = total_edges == 0 ? "(%u, %u, %lf)%n" : ", (%u, %u, %lf)%n";
    if (sscanf(cursor2, format, &u, &v, &w, &consumed) != 3) return nullptr;
    if (u > max_vertex) max_vertex = u;
    if (v > max_vertex) max_vertex = v;
    total_edges++;
    cursor2 += consumed;
    consumed = 0;
    if (sscanf(cursor2, "}%n", &consumed) == 0 && consumed > 0) {
      cursor2 += consumed;
      if (*cursor2 != '\0') return nullptr;
      break;
    }
  }
  Graph *g = create_graph(max_vertex + 1);
  if (!g) return nullptr;
  unsigned edge_index = 0;
  while (edge_index < total_edges) {
    unsigned u, v;
    double w;
    consumed = 0;
    const char *format = edge_index == 0 ? "(%u, %u, %lf)%n" : ", (%u, %u, %lf)%n";
    sscanf(cursor1, format, &u, &v, &w, &consumed);
    add_weighted_directed_edge(g, u, v, w);
    cursor1 += consumed;
    edge_index++;
  }
  return g;
}

[[nodiscard]] Graph *create_graph(unsigned n) {
  Graph *g = malloc(sizeof(Graph));
  Edge **edges = calloc(n, sizeof(Edge *));
  if (!g || (n > 0 && !edges)) {
    free(g);
    free(edges);
    return nullptr;
  }
  g->size = n;
  g->edges = edges;
  return g;
}

[[nodiscard]] Graph *create_directed_path(unsigned n) {
  Graph *g = create_graph(n);
  for (unsigned v = 1; v < n; v++) add_directed_edge(g, v - 1, v);
  return g;
}

[[nodiscard]] Graph *create_undirected_path(unsigned n) {
  Graph *g = create_graph(n);
  for (unsigned v = 1; v < n; v++) add_undirected_edge(g, v - 1, v);
  return g;
}

[[nodiscard]] Graph *create_cycle_graph(unsigned n) {
  Graph *g = create_graph(n);
  for (unsigned v = 0; v < n; v++) add_undirected_edge(g, v, (v + 1) % n);
  return g;
}

[[nodiscard]] Graph *create_star_graph(unsigned n) {
  Graph *g = create_graph(n);
  for (unsigned v = 1; v < n; v++) add_undirected_edge(g, 0, v);
  return g;
}

[[nodiscard]] Graph *create_wheel_graph(unsigned n) {
  Graph *g = create_graph(n);
  for (unsigned v = 1; v < n; v++) add_undirected_edge(g, 0, v);
  for (unsigned v = 2; v < n; v++) add_undirected_edge(g, v - 1, v);
  add_undirected_edge(g, n - 1, 1);
  return g;
}

[[nodiscard]] Graph *createComplete(unsigned n) {
  Graph *g = create_graph(n);
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = 0; v < n; v++)
      if (u != v)
        add_directed_edge(g, u, v);
  return g;
}

[[nodiscard]] Graph *create_hypercube(unsigned d) {
  unsigned n = 1;
  for (unsigned i = 0; i < d; i++) n *= 2;

  Graph *g = create_graph(n);
  if (!g) return nullptr;

  unsigned step = 1;
  for (unsigned dim = 0; dim < d; dim++) {
    for (unsigned u = 0; u < n; u++)
      if ((u / step) % 2 == 0)
        add_undirected_edge(g, u, u + step);
    step *= 2;
  }

  return g;
}

[[nodiscard]] Graph *create_prism_graph(unsigned n) {
  if (n < 3) return nullptr;

  Graph *g = create_graph(2 * n);
  if (!g) return nullptr;

  for (unsigned i = 0; i < n; i++) {
    unsigned next = (i + 1) % n;
    add_undirected_edge(g, i, next);
    add_undirected_edge(g, n + i, n + next);
    add_undirected_edge(g, i, n + i);
  }

  return g;
}

[[nodiscard]] Graph *create_moebius_ladder(unsigned n) {
  if (n < 2) return nullptr;

  unsigned num_vertices = 2 * n;
  Graph *g = create_graph(num_vertices);
  if (!g) return nullptr;

  for (unsigned i = 0; i < num_vertices; i++) {
    add_undirected_edge(g, i, (i + 1) % num_vertices);   // Outer 2n-cycle
  }

  for (unsigned i = 0; i < n; i++) {
    add_undirected_edge(g, i, i + n);                    // Antipodal rungs
  }

  return g;
}

[[nodiscard]] Graph *create_fan_graph(unsigned n) {
  if (n == 0) return nullptr;

  Graph *g = create_graph(n + 1);
  if (!g) return nullptr;

  for (unsigned i = 0; i + 1 < n; i++)
    add_undirected_edge(g, i, i + 1);

  for (unsigned i = 0; i < n; i++)
    add_undirected_edge(g, n, i);

  return g;
}

[[nodiscard]] Graph *create_grid_graph(unsigned rows, unsigned cols) {
  Graph *g = create_graph(rows * cols);
  if (!g) return nullptr;

  for (unsigned r = 0; r < rows; r++)
    for (unsigned c = 0; c < cols; c++) {
      unsigned u = r * cols + c;
      if (r + 1 < rows) add_undirected_edge(g, u, (r + 1) * cols + c);
      if (c + 1 < cols) add_undirected_edge(g, u, r * cols + (c + 1));
    }

  return g;
}

[[nodiscard]] Graph *create_complete_bipartite(unsigned m, unsigned n) {
  Graph *g = create_graph(m + n);
  if (!g) return nullptr;

  for (unsigned u = 0; u < m; u++)
    for (unsigned v = 0; v < n; v++)
      add_undirected_edge(g, u, m + v);

  return g;
}

[[nodiscard]] Graph *create_barabasi_albert(unsigned n, unsigned m) {
  if (m == 0 || m >= n) return nullptr;

  Graph *g = create_graph(n);
  if (!g) return nullptr;

  // Step 1: Initialize a connected core of m + 1 vertices (complete graph K_{m+1})
  unsigned init = m + 1;
  unsigned deg[n] = {};
  unsigned total_deg = 0;

  for (unsigned u = 0; u < init; u++)
    for (unsigned v = u + 1; v < init; v++) {
      add_undirected_edge(g, u, v);
      deg[u]++;
      deg[v]++;
      total_deg += 2;
    }

  // Step 2: Add remaining vertices one by one, attaching each to m distinct existing vertices
  // with probability proportional to vertex degree: P(i) = deg[i] / total_deg
  for (unsigned u = init; u < n; u++) {
    bool chosen[n] = {};
    unsigned added = 0;
    unsigned step_deg = total_deg;

    while (added < m) {
      unsigned r = (unsigned)rand() % step_deg;
      unsigned sum = 0;
      for (unsigned v = 0; v < u; v++) {
        if (chosen[v]) continue;
        sum += deg[v];
        if (r < sum) {
          chosen[v] = true;
          step_deg -= deg[v];
          add_undirected_edge(g, u, v);
          added++;
          break;
        }
      }
    }

    for (unsigned v = 0; v < u; v++)
      if (chosen[v]) {
        deg[v]++;
        deg[u]++;
        total_deg += 2;
      }
  }

  return g;
}

[[nodiscard]] Graph *create_kneser_graph(unsigned n, unsigned k) {
  if (k > n) return nullptr;
  if (k == 0) return create_graph(1);

  unsigned count = 0;
  bool subset[n] = {};
  while (next_subset(n, subset))
    if (count_subset_elements(n, subset) == k)
      count++;

  Graph *g = create_graph(count);
  if (!g) return nullptr;

  bool vertices[count][n] = {};
  unsigned index = 0;
  bool current[n] = {};
  while (next_subset(n, current))
    if (count_subset_elements(n, current) == k) {
      for (unsigned i = 0; i < n; i++) vertices[index][i] = current[i];
      index++;
    }

  for (unsigned u = 0; u < count; u++)
    for (unsigned v = u + 1; v < count; v++) {
      bool disjoint = true;
      for (unsigned i = 0; i < n; i++)
        if (vertices[u][i] && vertices[v][i]) {
          disjoint = false;
          break;
        }
      if (disjoint) add_undirected_edge(g, u, v);
    }

  return g;
}

[[nodiscard]] Graph *create_generalized_petersen(unsigned n, unsigned k) {
  if (n < 3 || k == 0 || k >= n) return nullptr;

  Graph *g = create_graph(2 * n);
  if (!g) return nullptr;

  for (unsigned i = 0; i < n; i++) {
    add_undirected_edge(g, i, (i + 1) % n);
    add_undirected_edge(g, i, n + i);
    unsigned inner_next = n + ((i + k) % n);
    if (!has_undirected_edge(g, n + i, inner_next))
      add_undirected_edge(g, n + i, inner_next);
  }

  return g;
}

[[nodiscard]] Graph *create_random(unsigned n, double p, bool directed, bool weighted) {
  if (p < 0 || p > 1) return nullptr;
  Graph *g = create_graph(n);
  for (unsigned u = 0; u < n; u++)
    for (unsigned v = directed ? 0 : u + 1; v < n; v++)
      if (u != v)
        if (rand() / ((double)RAND_MAX + 1) < p) {
          double weight = weighted ? 1 + (rand() / ((double)RAND_MAX + 1)) * 9 : 1;
          if (directed) add_weighted_directed_edge(g, u, v, weight); else add_weighted_undirected_edge(g, u, v, weight);
        }
  return g;
}

[[nodiscard]] Graph *copy_graph(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *copy = create_graph(g->size);
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      add_weighted_directed_edge(copy, v, e->destination, e->weight);
  return copy;
}

[[nodiscard]] Graph *createTranspose(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *transpose = create_graph(g->size);
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      add_weighted_directed_edge(transpose, e->destination, v, e->weight);
  return transpose;
}

[[nodiscard]] Graph *createUnweighted(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *g2 = create_graph(g->size);
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      add_directed_edge(g2, v, e->destination);
  return g2;
}

[[nodiscard]] Graph *createUndirected(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *g2 = create_graph(g->size);
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      add_weighted_undirected_edge(g2, v, e->destination, e->weight);
  return g2;
}

[[nodiscard]] Graph *create_complement(const Graph *g) {
  if (!g) return nullptr;

  Graph *c = create_graph(g->size);
  if (!c) return nullptr;

  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && !has_directed_edge(g, u, v))
        add_directed_edge(c, u, v);

  return c;
}

[[nodiscard]] Graph *create_complement_undirected(const Graph *g) {
  if (!is_valid(g)) return nullptr;

  Graph *c = create_graph(g->size);
  if (!c) return nullptr;

  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = u + 1; v < g->size; v++)
      if (!has_directed_edge(g, u, v) && !has_directed_edge(g, v, u))
        add_undirected_edge(c, u, v);

  return c;
}

[[nodiscard]] Graph *createDirectedLine(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *g2 = create_graph(count_directed_edges(g));
  unsigned i = 0;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *d = g->edges[u]; d; d = d->next) {
      unsigned j = 0;
      for (unsigned v = 0; v < g->size; v++)
        for (Edge *e = g->edges[v]; e; e = e->next) {
          if (d->destination == v)
            add_directed_edge(g2, i, j);
          j++;
        }
      i++;
    }
  return g2;
}

[[nodiscard]] Graph *createUndirectedLine(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *g2 = create_graph(count_undirected_edges(g));
  unsigned i = 0;
  for (unsigned u = 0; u < g->size; u++) {
    unsigned uSelf = 0;
    for (Edge *d = g->edges[u]; d; d = d->next) {
      if (u < d->destination || (u == d->destination && uSelf % 2 == 0)) {
        unsigned j = 0;
        for (unsigned v = 0; v < g->size; v++) {
          unsigned vSelf = 0;
          for (Edge *e = g->edges[v]; e; e = e->next) {
            if (v < e->destination || (v == e->destination && vSelf % 2 == 0)) {
              if (i < j && (u == v || u == e->destination || d->destination == v || d->destination == e->destination))
                add_undirected_edge(g2, i, j);
              if (i == j && (u == e->destination || d->destination == v))
                add_undirected_edge(g2, i, j);
              j++;
            }
            if (v == e->destination) vSelf++;
          }
        }
        i++;
      }
      if (u == d->destination) uSelf++;
    }
  }
  return g2;
}

[[nodiscard]] Graph *createUnderlying(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *g2 = create_graph(g->size);
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      if (v != e->destination && !has_undirected_edge(g2, v, e->destination))
        add_undirected_edge(g2, v, e->destination);
  return g2;
}

[[nodiscard]] Graph *find_minimum_spanning_tree_by_kruskal(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *tree = create_graph(g->size);
  if (!tree || g->size == 0) return tree;
  unsigned parents[g->size];
  for (unsigned v = 0; v < g->size; v++) parents[v] = v;
  while (true) {
    unsigned source = 0, target = 0;
    double minimum = INFINITY;
    for (unsigned v = 0; v < g->size; v++)
      for (Edge *e = g->edges[v]; e; e = e->next) {
        if (e->destination >= g->size) continue;
        unsigned root = v;
        while (root != parents[root]) root = parents[root];
        unsigned head = e->destination;
        while (head != parents[head]) head = parents[head];
        if (root != head && e->weight < minimum) {
          source = v;
          target = e->destination;
          minimum = e->weight;
        }
      }
    if (minimum == INFINITY) break;
    unsigned root = source;
    while (root != parents[root]) root = parents[root];
    unsigned head = target;
    while (head != parents[head]) head = parents[head];
    parents[root] = head;
    add_weighted_undirected_edge(tree, source, target, minimum);
  }
  return tree;
}

[[nodiscard]] Graph *find_minimum_spanning_tree_by_prim(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *tree = create_graph(g->size);
  if (!tree || g->size == 0) return tree;
  bool visited[g->size] = {};
  visited[0] = true;
  while (true) {
    unsigned source = 0, target = 0;
    double minimum = INFINITY;
    for (unsigned v = 0; v < g->size; v++)
      if (visited[v])
        for (Edge *e = g->edges[v]; e; e = e->next)
          if (e->destination < g->size && !visited[e->destination] && e->weight < minimum) {
            source = v;
            target = e->destination;
            minimum = e->weight;
          }
    if (minimum == INFINITY) break;
    visited[target] = true;
    add_weighted_undirected_edge(tree, source, target, minimum);
  }
  return tree;
}

[[nodiscard]] Graph *find_minimum_spanning_forest(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g)) return nullptr;
  Graph *forest = create_graph(g->size);
  if (!forest || g->size == 0) return forest;

  unsigned parent[g->size];
  for (unsigned v = 0; v < g->size; v++) parent[v] = v;

  while (true) {
    unsigned best_u = g->size, best_v = g->size;
    double min_weight = INFINITY;

    for (unsigned u = 0; u < g->size; u++)
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (u < e->destination && uf_find(parent, u) != uf_find(parent, e->destination) && e->weight < min_weight) {
          best_u = u;
          best_v = e->destination;
          min_weight = e->weight;
        }

    if (best_u == g->size) break;
    uf_union(parent, best_u, best_v);
    add_weighted_undirected_edge(forest, best_u, best_v, min_weight);
  }

  return forest;
}

[[nodiscard]] Graph *find_maximum_spanning_tree(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g)) return nullptr;
  if (g->size == 0) return create_graph(0);
  if (!is_weakly_connected(g)) return nullptr;

  Graph *tree = create_graph(g->size);
  if (!tree) return nullptr;

  unsigned parent[g->size];
  for (unsigned v = 0; v < g->size; v++) parent[v] = v;

  while (true) {
    unsigned best_u = g->size, best_v = g->size;
    double max_weight = -INFINITY;

    for (unsigned u = 0; u < g->size; u++)
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (u < e->destination && uf_find(parent, u) != uf_find(parent, e->destination) && e->weight > max_weight) {
          best_u = u;
          best_v = e->destination;
          max_weight = e->weight;
        }

    if (best_u == g->size) break;
    uf_union(parent, best_u, best_v);
    add_weighted_undirected_edge(tree, best_u, best_v, max_weight);
  }

  return tree;
}

[[nodiscard]] Graph *create_directed_barycentric_subdivision(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *g2 = create_graph(g->size + count_directed_edges(g));
  unsigned u = g->size;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next) {
      add_weighted_directed_edge(g2, v, u, e->weight);
      add_weighted_directed_edge(g2, u, e->destination, e->weight);
      u++;
    }
  return g2;
}

[[nodiscard]] Graph *create_undirected_barycentric_subdivision(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g)) return nullptr;
  unsigned n = g->size, m = count_undirected_edges(g);
  Graph *sub = create_graph(n + m);
  if (!sub) return nullptr;

  unsigned mid = n;
  for (unsigned u = 0; u < n; u++) {
    bool skip_loop = false;
    for (Edge *e = g->edges[u]; e; e = e->next) {
      unsigned v = e->destination;
      if (u > v) continue;
      if (u == v && (skip_loop = !skip_loop)) continue;
      add_weighted_undirected_edge(sub, u, mid, e->weight / 2.0);
      add_weighted_undirected_edge(sub, mid, v, e->weight / 2.0);
      mid++;
    }
  }
  return sub;
}

[[nodiscard]] Graph *createTransitiveClosure(const Graph *g) {
  if (!g) return nullptr;
  Graph *closure = create_graph(g->size);
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && has_path(g, u, v))
        add_directed_edge(closure, u, v);
  return closure;
}

[[nodiscard]] Graph *find_feedback_arc_set(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *fas = create_graph(g->size);
  if (g->size == 0 || !fas) return fas;
  unsigned n = g->size, p[n], best_p[n], pos[n], min_arcs = UINT_MAX;
  for (unsigned i = 0; i < n; i++) p[i] = i;
  do {
    unsigned arcs = 0;
    for (unsigned i = 0; i < n; i++) pos[p[i]] = i;
    for (unsigned u = 0; u < n; u++)
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination < n && pos[u] >= pos[e->destination])
          arcs++;
    if (arcs < min_arcs) {
      min_arcs = arcs;
      for (unsigned i = 0; i < n; i++) best_p[i] = p[i];
    }
  } while (next_permutation(n, p));
  for (unsigned i = 0; i < n; i++) pos[best_p[i]] = i;
  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < n && pos[u] >= pos[e->destination])
        add_weighted_directed_edge(fas, u, e->destination, e->weight);
  return fas;
}

[[nodiscard]] Graph *find_greedy_feedback_arc_set(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *fas = create_graph(g->size);
  if (g->size == 0 || !fas) return fas;
  unsigned n = g->size, in_deg[n] = {}, out_deg[n] = {}, order[n], pos[n], head = 0, tail = n;
  bool removed[n] = {};
  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < n && e->destination != u) {
        out_deg[u]++;
        in_deg[e->destination]++;
      }
  while (head < tail) {
    unsigned sink = UINT_MAX, source = UINT_MAX, best = UINT_MAX;
    int max_diff = INT_MIN;
    for (unsigned u = 0; u < n; u++) {
      if (removed[u]) continue;
      if (out_deg[u] == 0) { sink = u; break; }
      if (in_deg[u] == 0 && source == UINT_MAX) source = u;
      int diff = (int)out_deg[u] - (int)in_deg[u];
      if (diff > max_diff) {
        max_diff = diff;
        best = u;
      }
    }
    unsigned chosen = sink != UINT_MAX ? sink : (source != UINT_MAX ? source : best);
    removed[chosen] = true;
    if (sink != UINT_MAX) order[--tail] = chosen;
    else order[head++] = chosen;
    for (Edge *e = g->edges[chosen]; e; e = e->next)
      if (e->destination < n && !removed[e->destination] && e->destination != chosen)
        in_deg[e->destination]--;
    for (unsigned u = 0; u < n; u++)
      if (!removed[u] && u != chosen)
        for (Edge *e = g->edges[u]; e; e = e->next)
          if (e->destination == chosen)
            out_deg[u]--;
  }
  for (unsigned i = 0; i < n; i++) pos[order[i]] = i;
  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < n && pos[u] >= pos[e->destination])
        add_weighted_directed_edge(fas, u, e->destination, e->weight);
  return fas;
}

static void find_undirected_unweighted_feedback_edge_set_dfs(const Graph *g, unsigned v, unsigned parent, bool *visited, Graph *fes) {
  visited[v] = true;
  for (Edge *e = g->edges[v]; e; e = e->next)
    if (e->destination != parent && e->destination < g->size) {
      if (visited[e->destination]) {
        if (v < e->destination) add_undirected_edge(fes, v, e->destination);
        else if (v == e->destination) add_directed_edge(fes, v, e->destination);
      } else {
        find_undirected_unweighted_feedback_edge_set_dfs(g, e->destination, v, visited, fes);
      }
    }
}

[[nodiscard]] Graph *find_undirected_unweighted_feedback_edge_set(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *fes = create_graph(g->size);
  if (!fes || g->size == 0) return fes;
  bool visited[g->size] = {};
  for (unsigned v = 0; v < g->size; v++)
    if (!visited[v])
      find_undirected_unweighted_feedback_edge_set_dfs(g, v, g->size, visited, fes);
  return fes;
}

static void create_cactus_graph_dfs(
  const Graph *g, unsigned v, unsigned discovery[g->size], unsigned parent[g->size], bool taken[g->size][g->size], unsigned *timer)
{
  discovery[v] = ++(*timer);
  for (Edge *e = g->edges[v]; e; e = e->next) {
    if (e->destination >= g->size || e->destination == parent[v]) continue;
    if (discovery[e->destination] && discovery[e->destination] < discovery[v]) {
      bool free = true;
      for (unsigned u = v; u != e->destination; u = parent[u])
        if (taken[u][parent[u]]) {
          free = false;
          break;
        }
      if (free) {
        taken[v][e->destination] = taken[e->destination][v] = true;
        for (unsigned u = v; u != e->destination; u = parent[u]) taken[u][parent[u]] = taken[parent[u]][u] = true;
      }
    } else if (!discovery[e->destination]) {
      parent[e->destination] = v;
      create_cactus_graph_dfs(g, e->destination, discovery, parent, taken, timer);
    }
  }
}

[[nodiscard]] Graph *create_cactus_graph(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g) || !is_weakly_connected(g))
    return nullptr;

  Graph *cactus = create_graph(g->size);
  if (g->size == 0 || !cactus) return cactus;

  unsigned discovery[g->size] = {}, parent[g->size], timer = 0;
  bool taken[g->size][g->size] = {};
  for (unsigned v = 0; v < g->size; v++) parent[v] = g->size;

  create_cactus_graph_dfs(g, 0, discovery, parent, taken, &timer);

  for (unsigned u = 0; u < g->size; u++) {
    if (parent[u] != g->size)
      add_undirected_edge(cactus, u, parent[u]);
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (
        e->destination < g->size && u < e->destination &&
        parent[u] != e->destination && parent[e->destination] != u &&
        taken[u][e->destination]
      ) {
        add_undirected_edge(cactus, u, e->destination);
        taken[u][e->destination] = false;
      }
  }
  return cactus;
}

[[nodiscard]] Graph *createDualGraph(const Graph *g) {
  if (!g) return nullptr;
  if (g->size == 0) return create_graph(0);
  if (!g->edges) return nullptr;
  unsigned total = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next)
      total++;
  if (total == 0) return create_graph(1);
  unsigned sources[total];
  unsigned targets[total];
  double weights[total];
  unsigned occurrences[total];
  unsigned faces[total];
  for (unsigned i = 0; i < total; i++) faces[i] = UINT_MAX;
  for (unsigned v = 0, i = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next) {
      unsigned occurrence = 0;
      for (unsigned j = 0; j < i; j++)
        if (sources[j] == v && targets[j] == e->destination && weights[j] == e->weight)
          occurrence++;
      sources[i] = v;
      targets[i] = e->destination;
      weights[i] = e->weight;
      occurrences[i] = occurrence;
      i++;
    }
  unsigned face = 0;
  for (unsigned i = 0; i < total; i++)
    if (faces[i] == UINT_MAX) {
      unsigned current = i;
      while (current != UINT_MAX && faces[current] == UINT_MAX) {
        faces[current] = face;
        unsigned reverse_occurrence = sources[current] == targets[current] ? occurrences[current] ^ 1 : occurrences[current];
        unsigned occurrence = 0;
        unsigned next = UINT_MAX;
        for (unsigned v = 0, j = 0; v < g->size && next == UINT_MAX; v++) {
          unsigned first = j;
          for (Edge *e = g->edges[v]; e && next == UINT_MAX; e = e->next, j++)
            if (v == targets[current] && e->destination == sources[current] && e->weight == weights[current]) {
              if (occurrence == reverse_occurrence) next = e->next ? j + 1 : first;
              occurrence++;
            }
        }
        current = next;
      }
      face++;
    }
  Graph *dual = create_graph(face);
  for (unsigned i = 0; i < total; i++) {
    unsigned reverse_occurrence = sources[i] == targets[i] ? occurrences[i] ^ 1 : occurrences[i];
    unsigned r = UINT_MAX;
    for (unsigned j = 0; j < total && r == UINT_MAX; j++)
      if (sources[j] == targets[i] && targets[j] == sources[i] && weights[j] == weights[i] && occurrences[j] == reverse_occurrence)
        r = j;
    if (r != UINT_MAX && i < r) add_weighted_undirected_edge(dual, faces[i], faces[r], weights[i]);
  }
  return dual;
}

[[nodiscard]] Graph *createBipartiteDoubleCover(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *g2 = create_graph(g->size * 2);
  if (!g2) return nullptr;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next) {
      add_weighted_directed_edge(g2, v, e->destination + g->size, e->weight);
      add_weighted_directed_edge(g2, v + g->size, e->destination, e->weight);
    }
  return g2;
}

[[nodiscard]] Graph *create_strongly_connected_components_quotient(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  if (g->size == 0) return create_graph(0);
  unsigned *scc = get_strongly_connected_components(g);
  Graph *q = create_graph(count_strongly_connected_components(g));
  if (!scc || !q) {
    free(scc);
    delete_graph(q);
    return nullptr;
  }
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size && scc[u] != scc[e->destination] && !has_directed_edge(q, scc[u], scc[e->destination]))
        add_directed_edge(q, scc[u], scc[e->destination]);
  free(scc);
  return q;
}

[[nodiscard]] Graph *createDualHypergraphProjection(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *projection = create_graph(g->size);
  if (!projection) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      for (unsigned w = 0; w < g->size; w++)
        if (u != v && has_directed_edge(g, u, w) && has_directed_edge(g, w, v) && !has_directed_edge(projection, u, v))
          add_directed_edge(projection, u, v);
  return projection;
}

[[nodiscard]] Graph *create_clique_graph(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  unsigned n = g->size ? g->size : 1;
  bool subset[n] = {};
  unsigned numCliques = 0;
  do {
    if (is_maximal_clique(g, subset)) numCliques++;
  } while (g->size > 0 && next_subset(g->size, subset));
  bool cliques[numCliques ? numCliques : 1][n] = {};
  for (unsigned v = 0; v < n; v++) subset[v] = false;
  unsigned idx = 0;
  do {
    if (is_maximal_clique(g, subset)) {
      for (unsigned v = 0; v < g->size; v++)
        cliques[idx][v] = subset[v];
      idx++;
    }
  } while (g->size > 0 && next_subset(g->size, subset));
  Graph *cg = create_graph(numCliques);
  if (!cg) return nullptr;
  for (unsigned i = 0; i < numCliques; i++)
    for (unsigned j = i + 1; j < numCliques; j++)
      for (unsigned v = 0; v < g->size; v++)
        if (cliques[i][v] && cliques[j][v]) {
          add_undirected_edge(cg, i, j);
          break;
        }
  return cg;
}

[[nodiscard]] Graph *create_gomory_hu_tree(const Graph *g) {
  if (!g || (g->size > 0 && !g->edges)) return nullptr;
  Graph *tree = create_graph(g->size);
  if (g->size == 0 || !tree) return tree;
  unsigned p[g->size] = {};
  double fl[g->size] = {};
  for (unsigned s = 1; s < g->size; s++) {
    unsigned t = p[s];
    fl[s] = calculate_edmonds_karp_maximum_flow(g, s, t);
    for (unsigned v = s + 1; v < g->size; v++)
      if (p[v] == t) {
        Graph *copy = copy_graph(g);
        if (!copy) continue;
        add_weighted_directed_edge(copy, s, v, INFINITY);
        bool reachable = calculate_edmonds_karp_maximum_flow(copy, s, t) <= fl[s] + 1e-9;
        delete_graph(copy);
        if (reachable) p[v] = s;
      }
  }
  for (unsigned u = 1; u < g->size; u++) add_weighted_undirected_edge(tree, u, p[u], fl[u]);
  return tree;
}

[[nodiscard]] Graph *create_tree_decomposition(const Graph *g) {
  if (!g || g->size == 0 || !g->edges) return nullptr;
  bool eliminated[g->size] = {};
  unsigned parent[g->size];
  bool adjacent[g->size][g->size] = {};
  for (unsigned u = 0; u < g->size; u++) parent[u] = g->size;
  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < g->size)
        adjacent[u][e->destination] = true;
  for (unsigned step = 0; step < g->size; step++) {
    unsigned minimum_degree = g->size + 1;
    unsigned u = g->size;
    for (unsigned v = 0; v < g->size; v++) {
      if (eliminated[v]) continue;
      unsigned degree = 0;
      for (unsigned w = 0; w < g->size; w++)
        if (!eliminated[w] && adjacent[v][w])
          degree++;
      if (degree < minimum_degree) {
        minimum_degree = degree;
        u = v;
      }
    }
    if (u == g->size) break;
    unsigned neighbor_count = 0;
    unsigned neighbors[g->size];
    for (unsigned v = 0; v < g->size; v++)
      if (!eliminated[v] && adjacent[u][v])
        neighbors[neighbor_count++] = v;
    for (unsigned i = 0; i < neighbor_count; i++)
      for (unsigned j = i + 1; j < neighbor_count; j++) {
        adjacent[neighbors[i]][neighbors[j]] = true;
        adjacent[neighbors[j]][neighbors[i]] = true;
      }
    if (neighbor_count > 0) parent[u] = neighbors[0];
    eliminated[u] = true;
  }
  Graph *decomposition = create_graph(g->size);
  if (!decomposition) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    if (parent[u] != g->size)
      add_undirected_edge(decomposition, u, parent[u]);
  return decomposition;
}

[[nodiscard]] Graph *create_block_cut_tree(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  if (g->size == 0) return create_graph(0);

  Graph *u = createUnderlying(g);
  if (!u) return nullptr;

  unsigned n = u->size;
  bool is_cut[n] = {};
  for (unsigned v = 0; v < n; v++)
    is_cut[v] = isArticulationVertex(u, v);

  // Build G - A (the graph with all cut vertices removed)
  bool non_cut[n];
  for (unsigned v = 0; v < n; v++) non_cut[v] = !is_cut[v];
  Graph *without_cuts = createVertexSubgraph(u, non_cut);
  if (!without_cuts) {
    delete_graph(u);
    return nullptr;
  }

  // Group edges into biconnected components (blocks):
  // 1. Each connected component of G - A with at least one edge (or isolated non-cut vertex) forms a block.
  // 2. Each edge between two cut vertices forms its own 2-vertex block.
  unsigned max_blocks = n + count_undirected_edges(u);
  bool block_has_vertex[max_blocks ? max_blocks : 1][n] = {};
  bool visited_non_cut[n] = {};
  unsigned block_count = 0;

  for (unsigned v = 0; v < n; v++) {
    if (is_cut[v] || visited_non_cut[v]) continue;
    bool *comp = getVerticesReachableFrom(without_cuts, v);
    if (!comp) {
      delete_graph(without_cuts);
      delete_graph(u);
      return nullptr;
    }
    for (unsigned w = 0; w < n; w++)
      if (!is_cut[w] && comp[w]) {
        visited_non_cut[w] = true;
        block_has_vertex[block_count][w] = true;
        // Include all adjacent cut vertices in this block
        for (Edge *e = u->edges[w]; e; e = e->next)
          if (e->destination < n && is_cut[e->destination])
            block_has_vertex[block_count][e->destination] = true;
      }
    free(comp);
    block_count++;
  }

  // Add a 2-vertex block for every edge between two cut vertices
  for (unsigned v = 0; v < n; v++)
    if (is_cut[v])
      for (Edge *e = u->edges[v]; e; e = e->next)
        if (e->destination < n && is_cut[e->destination] && v < e->destination) {
          block_has_vertex[block_count][v] = true;
          block_has_vertex[block_count][e->destination] = true;
          block_count++;
        }

  delete_graph(without_cuts);
  delete_graph(u);

  // Assign indices: [0 .. block_count - 1] for blocks, followed by cut vertices
  unsigned cut_index[n];
  unsigned total_vertices = block_count;
  for (unsigned v = 0; v < n; v++)
    if (is_cut[v])
      cut_index[v] = total_vertices++;

  Graph *bct = create_graph(total_vertices);
  if (!bct) return nullptr;

  // Connect each cut vertex to every block containing it
  for (unsigned b = 0; b < block_count; b++)
    for (unsigned v = 0; v < n; v++)
      if (is_cut[v] && block_has_vertex[b][v])
        add_undirected_edge(bct, b, cut_index[v]);

  return bct;
}

[[nodiscard]] Graph *find_directed_bridges(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  Graph *bridges = create_graph(g->size);
  if (!bridges) return nullptr;

  bool added[g->size ? g->size : 1][g->size ? g->size : 1] = {};

  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next) {
      unsigned v = e->destination;
      if (e->destination >= g->size || u == v || added[u][v]) continue;
      if (is_directed_bridge(g, u, v)) {
        add_weighted_directed_edge(bridges, u, v, e->weight);
        added[u][v] = true;
      }
    }

  return bridges;
}

[[nodiscard]] Graph *find_undirected_bridges(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  Graph *bridges = create_graph(g->size);
  if (!bridges) return nullptr;

  bool added[g->size ? g->size : 1][g->size ? g->size : 1] = {};

  for (unsigned u = 0; u < g->size; u++)
    for (Edge *e = g->edges[u]; e; e = e->next) {
      unsigned v = e->destination;
      if (e->destination >= g->size || u == v || added[u][v]) continue;
      if (is_undirected_bridge(g, u, v)) {
        add_weighted_undirected_edge(bridges, u, v, e->weight);
        added[u][v] = added[v][u] = true;
      }
    }

  return bridges;
}

[[nodiscard]] Graph *create_transitive_reduction(const Graph *g) {
  if (!is_valid(g)) return nullptr;
  unsigned n = g->size;
  Graph *tr = create_graph(n);
  if (!tr) return nullptr;

  // Reachability matrix: reach[u][v] is true iff there is a directed path of length >= 1 from u to v
  bool reach[n ? n : 1][n ? n : 1] = {};
  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next)
      if (e->destination < n)
        reach[u][e->destination] = true;

  for (unsigned k = 0; k < n; k++)
    for (unsigned i = 0; i < n; i++)
      for (unsigned j = 0; j < n; j++)
        if (reach[i][k] && reach[k][j])
          reach[i][j] = true;

  // An edge u -> v belongs to the transitive reduction iff u -> v is in G (with u != v)
  // and there is no intermediate vertex w != u, v such that u ->+ w and w ->+ v.
  bool added[n ? n : 1][n ? n : 1] = {};
  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next) {
      unsigned v = e->destination;
      if (e->destination >= n || u == v || added[u][v]) continue;

      bool redundant = false;
      for (unsigned w = 0; w < n; w++)
        if (w != u && w != v && reach[u][w] && reach[w][v]) {
          redundant = true;
          break;
        }

      if (!redundant) {
        add_weighted_directed_edge(tr, u, v, e->weight);
        added[u][v] = true;
      }
    }

  return tr;
}

[[nodiscard]] Graph *create_mycielskian(const Graph *g) {
  if (!is_valid(g) || !is_undirected(g)) return nullptr;
  unsigned n = g->size;
  if (n == 0) return create_graph(0);

  // Mycielskian M(G) has 2n + 1 vertices:
  // 0 .. n - 1       : original vertices v_i
  // n .. 2n - 1      : shadow vertices u_i
  // 2n               : universal apex vertex w
  Graph *m = create_graph(2 * n + 1);
  if (!m) return nullptr;

  unsigned w = 2 * n;
  for (unsigned i = 0; i < n; i++) {
    add_undirected_edge(m, n + i, w);
    for (Edge *e = g->edges[i]; e; e = e->next) {
      unsigned j = e->destination;
      if (i < j) {
        add_undirected_edge(m, i, j);
        add_undirected_edge(m, i, n + j);
        add_undirected_edge(m, n + i, j);
      }
    }
  }

  return m;
}

[[nodiscard]] Graph *createPower(const Graph *g, unsigned k) {
  if (!g) return nullptr;
  Graph *power = create_graph(g->size);
  for (unsigned u = 0; u < g->size; u++)
    for (unsigned v = 0; v < g->size; v++)
      if (u != v && calculate_unweighted_distance(g, u, v) <= k)
        add_directed_edge(power, u, v);
  return power;
}

[[nodiscard]] Graph *create_graph_without_vertex(const Graph *g, unsigned v) {
  if (!is_valid(g) || v >= g->size) return nullptr;
  Graph *copy = copy_graph(g);
  if (!copy) return nullptr;
  deleteVertex(copy, v);
  return copy;
}

[[nodiscard]] Graph *get_minimum_spanning_arborescence(const Graph *g, unsigned root) {
  if (!is_valid(g) || root >= g->size) return nullptr;
  unsigned n = g->size;
  if (n == 1) return create_graph(1);

  bool *reachable = getVerticesReachableFrom(g, root);
  if (!reachable) return nullptr;
  for (unsigned v = 0; v < n; v++)
    if (!reachable[v]) {
      free(reachable);
      return nullptr;
    }
  free(reachable);

  // Step 1: For every vertex v != root, pick a minimum-weight incoming edge (in_u[v], v)
  unsigned in_u[n];
  double in_w[n];
  for (unsigned v = 0; v < n; v++) {
    in_u[v] = n;
    in_w[v] = INFINITY;
  }
  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next) {
      unsigned v = e->destination;
      if (v != root && u != v && e->weight < in_w[v]) {
        in_w[v] = e->weight;
        in_u[v] = u;
      }
    }

  // Step 2: Detect if the chosen incoming edges contain a directed cycle
  unsigned state[n] = {}; // 0 = unvisited, 1 = visiting, 2 = visited
  unsigned cycle_id[n];
  for (unsigned v = 0; v < n; v++) cycle_id[v] = n;
  unsigned cycle_count = 0;

  for (unsigned start = 0; start < n; start++) {
    if (start == root || state[start] != 0) continue;
    unsigned curr = start;
    while (curr != root && state[curr] == 0) {
      state[curr] = 1;
      curr = in_u[curr];
    }
    if (curr != root && state[curr] == 1) {
      unsigned node = curr;
      do {
        cycle_id[node] = cycle_count;
        node = in_u[node];
      } while (node != curr);
      cycle_count++;
    }
    curr = start;
    while (curr != root && state[curr] == 1) {
      state[curr] = 2;
      curr = in_u[curr];
    }
  }

  // Base case: No cycles found
  if (cycle_count == 0) {
    Graph *msa = create_graph(n);
    if (!msa) return nullptr;
    for (unsigned v = 0; v < n; v++)
      if (v != root)
        add_weighted_directed_edge(msa, in_u[v], v, in_w[v]);
    return msa;
  }

  // Step 3: Contract each cycle into a single super-vertex
  unsigned comp[n];
  unsigned comp_count = 0;
  unsigned cycle_comp[cycle_count];
  for (unsigned c = 0; c < cycle_count; c++) cycle_comp[c] = n;

  for (unsigned v = 0; v < n; v++) {
    if (cycle_id[v] == n) {
      comp[v] = comp_count++;
    } else {
      unsigned c = cycle_id[v];
      if (cycle_comp[c] == n) cycle_comp[c] = comp_count++;
      comp[v] = cycle_comp[c];
    }
  }

  // Build contracted graph with adjusted edge weights w'(u, v) = w(u, v) - in_w[v]
  Graph *contracted = create_graph(comp_count);
  if (!contracted) return nullptr;

  double best_w[comp_count][comp_count];
  unsigned orig_u[comp_count][comp_count];
  unsigned orig_v[comp_count][comp_count];
  for (unsigned i = 0; i < comp_count; i++)
    for (unsigned j = 0; j < comp_count; j++)
      best_w[i][j] = INFINITY;

  for (unsigned u = 0; u < n; u++)
    for (Edge *e = g->edges[u]; e; e = e->next) {
      unsigned v = e->destination;
      unsigned cu = comp[u], cv = comp[v];
      if (cu == cv || cv == comp[root]) continue;
      double adjusted = e->weight - (cycle_id[v] != n ? in_w[v] : 0.0);
      if (adjusted < best_w[cu][cv]) {
        best_w[cu][cv] = adjusted;
        orig_u[cu][cv] = u;
        orig_v[cu][cv] = v;
      }
    }

  for (unsigned cu = 0; cu < comp_count; cu++)
    for (unsigned cv = 0; cv < comp_count; cv++)
      if (isfinite(best_w[cu][cv]))
        add_weighted_directed_edge(contracted, cu, cv, best_w[cu][cv]);

  // Step 4: Recursively solve on the contracted graph and expand cycles
  Graph *sub_msa = get_minimum_spanning_arborescence(contracted, comp[root]);
  delete_graph(contracted);
  if (!sub_msa) return nullptr;

  for (unsigned cu = 0; cu < comp_count; cu++)
    for (Edge *e = sub_msa->edges[cu]; e; e = e->next) {
      unsigned cv = e->destination;
      unsigned u = orig_u[cu][cv];
      unsigned v = orig_v[cu][cv];
      in_u[v] = u;
      in_w[v] = best_w[cu][cv] + (cycle_id[v] != n ? in_w[v] : 0.0);
    }
  delete_graph(sub_msa);

  Graph *msa = create_graph(n);
  if (!msa) return nullptr;
  for (unsigned v = 0; v < n; v++)
    if (v != root)
      add_weighted_directed_edge(msa, in_u[v], v, in_w[v]);

  return msa;
}

[[nodiscard]] Graph *createVertexSubgraph(const Graph *g, const bool *set) {
  if (!is_valid(g) || !set) return nullptr;
  Graph *g2 = create_graph(g->size);
  for (unsigned v = 0; v < g->size; v++)
    if (set[v])
      for (Edge *e = g->edges[v]; e; e = e->next)
        if (e->destination < g->size && set[e->destination])
          add_weighted_directed_edge(g2, v, e->destination, e->weight);
  return g2;
}

[[nodiscard]] Graph *createEdgeSubgraph(const Graph *g, const bool *set) {
  if (!g || (g->size > 0 && !g->edges) || !set) return nullptr;
  Graph *g2 = create_graph(g->size);
  unsigned i = 0;
  for (unsigned v = 0; v < g->size; v++)
    for (Edge *e = g->edges[v]; e; e = e->next) {
      if (set[i])
        add_weighted_directed_edge(g2, v, e->destination, e->weight);
      i++;
    }
  return g2;
}

[[nodiscard]] Graph *create_induced_subgraph(const Graph *g, const bool *set) {
  if (!g || (g->size > 0 && (!g->edges || !set))) return nullptr;
  unsigned vertices = 0, map[g->size];
  for (unsigned u = 0; u < g->size; u++)
    map[u] = set[u] ? vertices++ : UINT_MAX;
  Graph *subgraph = create_graph(vertices);
  if (!subgraph) return nullptr;
  for (unsigned u = 0; u < g->size; u++)
    if (set[u])
      for (Edge *e = g->edges[u]; e; e = e->next)
        if (e->destination < g->size && set[e->destination])
          add_weighted_directed_edge(subgraph, map[u], map[e->destination], e->weight);
  return subgraph;
}

[[nodiscard]] Graph *createUnion(const Graph *g1, const Graph *g2) {
  if (!g1 || (g1->size > 0 && !g1->edges) || !g2 || (g2->size > 0 && !g2->edges)) return nullptr;
  Graph *g3 = create_graph(unsignedMaximum(g1->size, g2->size));
  for (unsigned v = 0; v < g1->size; v++)
    for (Edge *e = g1->edges[v]; e; e = e->next)
      if (!has_directed_edge(g3, v, e->destination))
        add_weighted_directed_edge(g3, v, e->destination, e->weight);
  for (unsigned v = 0; v < g2->size; v++)
    for (Edge *e = g2->edges[v]; e; e = e->next)
      if (!has_directed_edge(g3, v, e->destination))
        add_weighted_directed_edge(g3, v, e->destination, e->weight);
  return g3;
}

[[nodiscard]] Graph *createDisjointUnion(const Graph *g1, const Graph *g2) {
  if (!g1 || (g1->size > 0 && !g1->edges) || !g2 || (g2->size > 0 && !g2->edges)) return nullptr;
  Graph *g3 = create_graph(g1->size + g2->size);
  for (unsigned v = 0; v < g1->size; v++)
    for (Edge *e = g1->edges[v]; e; e = e->next)
      add_weighted_directed_edge(g3, v, e->destination, e->weight);
  for (unsigned v = 0; v < g2->size; v++)
    for (Edge *e = g2->edges[v]; e; e = e->next)
      add_weighted_directed_edge(g3, g1->size + v, g1->size + e->destination, e->weight);
  return g3;
}

[[nodiscard]] Graph *create_cartesian_product(const Graph *g1, const Graph *g2) {
  if (!g1 || (g1->size > 0 && !g1->edges) || !g2 || (g2->size > 0 && !g2->edges)) return nullptr;
  Graph *g3 = create_graph(g1->size * g2->size);
  for (unsigned u = 0; u < g1->size; u++)
    for (unsigned v = 0; v < g2->size; v++) {
      for (Edge *e = g2->edges[v]; e; e = e->next)
        add_weighted_directed_edge(g3, u * g2->size + v, u * g2->size + e->destination, e->weight);
      for (Edge *e = g1->edges[u]; e; e = e->next)
        add_weighted_directed_edge(g3, u * g2->size + v, e->destination * g2->size + v, e->weight);
    }
  return g3;
}

[[nodiscard]] Graph *createTensorProduct(const Graph *g1, const Graph *g2) {
  if (!g1 || (g1->size > 0 && !g1->edges) || !g2 || (g2->size > 0 && !g2->edges)) return nullptr;
  Graph *g3 = create_graph(g1->size * g2->size);
  for (unsigned u = 0; u < g1->size; u++)
    for (unsigned v = 0; v < g2->size; v++)
      for (Edge *e1 = g1->edges[u]; e1; e1 = e1->next)
        for (Edge *e2 = g2->edges[v]; e2; e2 = e2->next)
          add_weighted_directed_edge(g3, u * g2->size + v, e1->destination * g2->size + e2->destination, e1->weight * e2->weight);
  return g3;
}

[[nodiscard]] Graph *createLexicographicalProduct(const Graph *g1, const Graph *g2) {
  if (!g1 || (g1->size > 0 && !g1->edges) || !g2 || (g2->size > 0 && !g2->edges)) return nullptr;
  Graph *g3 = create_graph(g1->size * g2->size);
  for (unsigned u = 0; u < g1->size; u++)
    for (unsigned v = 0; v < g2->size; v++)
      for (Edge *e = g2->edges[v]; e; e = e->next)
        add_weighted_directed_edge(g3, u * g2->size + v, u * g2->size + e->destination, e->weight);
  for (unsigned u = 0; u < g1->size; u++)
    for (Edge *e = g1->edges[u]; e; e = e->next)
      for (unsigned v = 0; v < g2->size; v++)
        for (unsigned w = 0; w < g2->size; w++)
          add_weighted_directed_edge(g3, u * g2->size + v, e->destination * g2->size + w, e->weight);
  return g3;
}

[[nodiscard]] Graph *createStrongProduct(const Graph *g1, const Graph *g2) {
  if (!g1 || (g1->size > 0 && !g1->edges) || !g2 || (g2->size > 0 && !g2->edges)) return nullptr;
  Graph *product = create_graph(g1->size * g2->size);
  if (!product) return nullptr;
  for (unsigned u = 0; u < g1->size; u++)
    for (unsigned v = 0; v < g2->size; v++) {
      for (Edge *e2 = g2->edges[v]; e2; e2 = e2->next)
        add_weighted_directed_edge(product, u * g2->size + v, u * g2->size + e2->destination, e2->weight);
      for (Edge *e1 = g1->edges[u]; e1; e1 = e1->next)
        add_weighted_directed_edge(product, u * g2->size + v, e1->destination * g2->size + v, e1->weight);
      for (Edge *e1 = g1->edges[u]; e1; e1 = e1->next)
        for (Edge *e2 = g2->edges[v]; e2; e2 = e2->next)
          add_weighted_directed_edge(product, u * g2->size + v, e1->destination * g2->size + e2->destination, e1->weight * e2->weight);
    }
  return product;
}

[[nodiscard]] Graph *createRootedProduct(const Graph *g1, const Graph *g2) {
  if (!g1 || (g1->size > 0 && !g1->edges) || !g2 || (g2->size > 0 && !g2->edges)) return nullptr;
  unsigned n = g1->size;
  if (g2->size > 1) n += g1->size * (g2->size - 1);
  Graph *result = create_graph(n);
  if (!result) return nullptr;
  for (unsigned u = 0; u < g1->size; u++)
    for (Edge *e = g1->edges[u]; e; e = e->next)
      add_weighted_directed_edge(result, u, e->destination, e->weight);
  for (unsigned u = 0; u < g1->size; u++)
    for (unsigned v = 0; v < g2->size; v++) {
      unsigned mapped_source = (v == 0) ? u : g1->size + u * (g2->size - 1) + (v - 1);
      for (Edge *e = g2->edges[v]; e; e = e->next) {
        unsigned mapped_destination = (e->destination == 0) ? u : g1->size + u * (g2->size - 1) + (e->destination - 1);
        add_weighted_directed_edge(result, mapped_source, mapped_destination, e->weight);
      }
    }
  return result;
}

[[nodiscard]] Graph *create_modular_product(const Graph *g1, const Graph *g2) {
  if (!g1 || !g2) return nullptr;
  Graph *g = create_graph(g1->size * g2->size);
  if (!g) return nullptr;
  for (unsigned u = 0; u < g1->size; u++)
    for (unsigned v = 0; v < g2->size; v++)
      for (unsigned up = 0; up < g1->size; up++)
        for (unsigned vp = 0; vp < g2->size; vp++)
          if (u != up && v != vp && has_directed_edge(g1, u, up) == has_directed_edge(g2, v, vp))
            add_directed_edge(g, u * g2->size + v, up * g2->size + vp);
  return g;
}

[[nodiscard]] Graph *create_corona_product(const Graph *g1, const Graph *g2) {
  if (!is_valid(g1) || !is_valid(g2)) return nullptr;
  unsigned n1 = g1->size, n2 = g2->size;
  Graph *corona = create_graph(n1 + n1 * n2);
  if (!corona) return nullptr;

  for (unsigned u = 0; u < n1; u++)
    for (Edge *e = g1->edges[u]; e; e = e->next)
      add_weighted_directed_edge(corona, u, e->destination, e->weight);

  for (unsigned u = 0; u < n1; u++) {
    unsigned offset = n1 + u * n2;
    for (unsigned v = 0; v < n2; v++) {
      add_undirected_edge(corona, u, offset + v);
      for (Edge *e = g2->edges[v]; e; e = e->next)
        add_weighted_directed_edge(corona, offset + v, offset + e->destination, e->weight);
    }
  }
  return corona;
}

[[nodiscard]] Graph *create_join(const Graph *g1, const Graph *g2) {
  if (!is_valid(g1) || !is_valid(g2)) return nullptr;
  unsigned n1 = g1->size;
  unsigned n2 = g2->size;

  Graph *join = create_graph(n1 + n2);
  if (!join) return nullptr;

  for (unsigned u = 0; u < n1; u++)
    for (Edge *e = g1->edges[u]; e; e = e->next)
      add_weighted_directed_edge(join, u, e->destination, e->weight);

  for (unsigned u = 0; u < n2; u++)
    for (Edge *e = g2->edges[u]; e; e = e->next)
      add_weighted_directed_edge(join, n1 + u, n1 + e->destination, e->weight);

  for (unsigned u = 0; u < n1; u++)
    for (unsigned v = 0; v < n2; v++)
      add_undirected_edge(join, u, n1 + v);

  return join;
}



int main() {
  return 0;
}
