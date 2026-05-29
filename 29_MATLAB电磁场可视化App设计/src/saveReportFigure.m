function saveReportFigure(figHandle, filename)
%SAVEREPORTFIGURE Save a figure to assets/report_figures using relative path.

outputDir = fullfile("assets", "report_figures");
if ~exist(outputDir, "dir")
    mkdir(outputDir);
end

exportgraphics(figHandle, fullfile(outputDir, filename), "Resolution", 300);

end
